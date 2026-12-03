#include "MainWindow.h"

#include <QSize>
#include <QGuiApplication>
#include <QScreen>
#include <QMenu>
#include <QMenuBar>
#include <QAction>

MainWindow::MainWindow(QObject* parent) 
{
	setObjectName("MainWindow");
	setWindowTitle("MeshView");

	QMenuBar* bar = menuBar();

	QMenu* file_menu = bar->addMenu("File");
	QAction* new_scene = file_menu->addAction("New Scene");
	QAction* import_model = file_menu->addAction("Import Model");
	QAction* save_scene = file_menu->addAction("Save scene");
	QAction* exit = file_menu->addAction("Exit");

	QMenu* edit_menu = bar->addMenu("Edit");
	QAction* delete_obj = edit_menu->addAction("Delete object");
	QAction* duplicate = edit_menu->addAction("Duplicate");
	QAction* undo = edit_menu->addAction("Undo");
	QAction* redo = edit_menu->addAction("Redo");

	QMenu* add_menu = bar->addMenu("Add");
	QAction* add_cube = add_menu->addAction("Cube");
	QAction* add_sphere = add_menu->addAction("Sphere");
	QAction* add_cylinder = add_menu->addAction("Cylinder");
	QAction* add_plane = add_menu->addAction("Plane");
	QAction* add_point_light = add_menu->addAction("Point Light");

	QScreen* screen = QGuiApplication::primaryScreen();
	QSize screen_size = screen->size();
	resize(screen_size);

	m_openGl = new OpenGLWidget(screen_size.width(), screen_size.height(), this);

	setCentralWidget(m_openGl);
}
