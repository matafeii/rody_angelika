import sys
from PyQt6.QtWidgets import (QApplication, QMainWindow, QTreeView, QTableWidget, QTableWidgetItem, 
                             QGraphicsView, QGraphicsScene, QGraphicsRectItem, QGraphicsTextItem, 
                             QFileDialog, QMessageBox, QSplitter, QVBoxLayout, QWidget, QMenuBar, 
                             QToolBar, QStatusBar, QHeaderView)
from PyQt6.QtGui import QAction, QPen, QBrush, QColor, QFont
from PyQt6.QtCore import Qt, QAbstractItemModel, QModelIndex, QVariant
from struct import unpack, pack
import os

class AngNode:
    def __init__(self, node_type='Panel', properties=None, children=None):
        self.type = node_type
        self.properties = properties or {'x': 10, 'y': 10, 'width': 100, 'height': 50, 'text': 'Sample'}
        self.children = children or []

class AngModel(QAbstractItemModel):
    def __init__(self, parent=None):
        super().__init__(parent)
        self.root = AngNode()
        self.node_from_index = {}

    def rowCount(self, parent=QModelIndex()):
        if parent.isValid():
            node = self.node_from_index.get(parent.internalId(), self.root)
            return len(node.children)
        return 1 if self.root.children else 0  # root children

    def columnCount(self, parent=QModelIndex()):
        return 2

    def data(self, index, role=Qt.ItemDataRole.DisplayRole):
        if not index.isValid() or role != Qt.ItemDataRole.DisplayRole:
            return QVariant()
        node = self.get_node(index)
        col = index.column()
        if col == 0:
            return QVariant(node.type)
        elif col == 1:
            return QVariant(node.properties.get('name', node.type))
        return QVariant()

    def setData(self, index, value, role=Qt.ItemDataRole.EditRole):
        if role != Qt.ItemDataRole.EditRole:
            return False
        node = self.get_node(index)
        col = index.column()
        if col == 0:
            node.type = value
        elif col == 1:
            node.properties['name'] = value
        self.dataChanged.emit(index, index)
        return True

    def flags(self, index):
        return Qt.ItemFlag.ItemIsEditable | Qt.ItemFlag.ItemIsEnabled | Qt.ItemFlag.ItemIsSelectable

    def headerData(self, section, orientation, role=Qt.ItemDataRole.DisplayRole):
        if role == Qt.ItemDataRole.DisplayRole and orientation == Qt.Orientation.Horizontal:
            return 'Type' if section == 0 else 'Name'
        return QVariant()

    def index(self, row, column, parent=QModelIndex()):
        if not self.hasIndex(row, column, parent):
            return QModelIndex()
        node = self.get_node(parent)
        child = node.children[row] if row < len(node.children) else None
        if child:
            return self.createIndex(row, column, id(child))
        return QModelIndex()

    def parent(self, index):
        return QModelIndex()  # Simplified

    def get_node(self, index):
        if not index.isValid():
            return self.root
        return self.node_from_index.get(index.internalId(), self.root)

    def load_root(self, root):
        self.beginResetModel()
        self.root = root
        self._populate_index(root)
        self.endResetModel()

    def _populate_index(self, node):
        self.node_from_index[id(node)] = node
        for child in node.children:
            self._populate_index(child)

class AngParser:
    @staticmethod
    def load(filename):
        try:
            with open(filename, 'rb') as f:
                data = f.read()
            stream = 0
            magic = unpack('<I', data[stream:stream+4])[0]
            stream += 4
            if magic != 0x314E4741:  # ANG1
                return None
            root = AngParser.parse_node(data, stream)
            return root
        except:
            return None

    @staticmethod
    def parse_node(data, stream):
        if stream + 4 > len(data):
            return None
        type_id = unpack('<I', data[stream:stream+4])[0]
        stream += 4
        node_type = ['Panel', 'Window', 'Button'][min(type_id % 3, 2)]
        node = AngNode(node_type)
        if stream + 2 > len(data):
            return node
        child_count = unpack('<H', data[stream:stream+2])[0]
        stream += 2
        node.children = []
        for _ in range(child_count):
            child = AngParser.parse_node(data, stream)
            if child:
                node.children.append(child)
                stream += 8  # dummy advance
            else:
                break
        return node

    @staticmethod
    def save(filename, root):
        # Dummy save matching load
        with open(filename, 'wb') as f:
            f.write(pack('<I', 0x314E4741))
            AngParser.write_node(f, root)
        return True

    @staticmethod
    def write_node(f, node):
        type_id = {'Window':1, 'Button':2, 'Panel':0}.get(node.type, 0)
        f.write(pack('<I', type_id))
        f.write(pack('<H', len(node.children)))
        for child in node.children:
            AngParser.write_node(f, child)

class UiRenderer:
    def __init__(self, scene):
        self.scene = scene

    def render(self, model):
        self.scene.clear()
        root_node = model.root
        self.render_node(root_node, 0, 0)

    def render_node(self, node, x, y):
        w = node.properties.get('width', 100)
        h = node.properties.get('height', 50)
        nx = x + node.properties.get('x', 0)
        ny = y + node.properties.get('y', 0)
        rect = QGraphicsRectItem(nx, ny, w, h)
        color = {'Window': QColor(0,0,255,100), 'Button': QColor(255,0,0,100), 'Panel': QColor(128,128,128,100)}
        rect.setBrush(QBrush(color.get(node.type, QColor(200,200,200,100))))
        rect.setPen(QPen(Qt.GlobalColor.black))
        self.scene.addItem(rect)
        text = QGraphicsTextItem(node.properties.get('text', node.type))
        text.setPos(nx + 5, ny + 5)
        self.scene.addItem(text)
        cx = nx
        for child in node.children:
            self.render_node(child, cx, ny + h)
            cx += child.properties.get('width', 100) + 5
        return rect

class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Rody's Angelica Editor")
        self.setGeometry(100, 100, 1200, 800)
        self.model = AngModel()
        self.root_node = None

        central = QWidget()
        self.setCentralWidget(central)
        layout = QVBoxLayout(central)

        menubar = self.menuBar()
        file_menu = menubar.addMenu('File')
        open_act = QAction('Open', self)
        open_act.triggered.connect(self.open_file)
        save_act = QAction('Save', self)
        save_act.triggered.connect(self.save_file)
        file_menu.addAction(open_act)
        file_menu.addAction(save_act)

        self.splitter = QSplitter(Qt.Orientation.Horizontal)
        layout.addWidget(self.splitter)

        self.tree = QTreeView()
        self.tree.setModel(self.model)
        self.tree.clicked.connect(self.on_tree_clicked)
        self.splitter.addWidget(self.tree)

        self.props = QTableWidget(0, 2)
        self.props.setHorizontalHeaderLabels(['Property', 'Value'])
        self.splitter.addWidget(self.props)

        self.scene = QGraphicsScene()
        self.view = QGraphicsView(self.scene)
        self.splitter.addWidget(self.view)
        self.renderer = UiRenderer(self.scene)

        self.statusBar = QStatusBar()
        self.setStatusBar(self.statusBar)

    def open_file(self):
        fname = QFileDialog.getOpenFileName(self, 'Open .ang', '', 'ANG files (*.ang)')[0]
        if fname:
            node = AngParser.load(fname)
            if node:
                self.model.load_root(node)
                self.root_node = node
                self.renderer.render(self.model)
                self.statusBar.showMessage(f"Loaded {fname}")

    def save_file(self):
        if not self.root_node:
            return
        fname = QFileDialog.getSaveFileName(self, 'Save .ang', 'out.ang', 'ANG files (*.ang)')[0]
        if fname:
            AngParser.save(fname, self.root_node)
            self.statusBar.showMessage(f"Saved {fname}")

    def on_tree_clicked(self, index):
        node = self.model.get_node(index)
        self.props.setRowCount(0)
        for k, v in node.properties.items():
            row = self.props.rowCount()
            self.props.insertRow(row)
            self.props.setItem(row, 0, QTableWidgetItem(str(k)))
            self.props.setItem(row, 1, QTableWidgetItem(str(v)))
        self.renderer.render(self.model)

if __name__ == '__main__':
    app = QApplication(sys.argv)
    win = MainWindow()
    win.show()
    sys.exit(app.exec())

