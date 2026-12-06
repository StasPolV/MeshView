#include "MainWindow.h"

#include "SceneOutliner.h"

#include <QSize>
#include <QGuiApplication>
#include <QScreen>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QDockWidget>
#include <QFileDialog>

#include "../scene/Model.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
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


	QDockWidget* outliner_dock = new QDockWidget("Outliner", this);
	outliner_dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
	outliner_dock->setObjectName("outliner_dock");

	QMenu* view_menu = bar->addMenu("View");
	view_menu->addAction(outliner_dock->toggleViewAction());

	QScreen* screen = QGuiApplication::primaryScreen();
	QSize screen_size = screen->size();
	resize(screen_size);

	m_cur_scene = std::make_shared<Scene>();

	m_openGl = new OpenGLWidget(m_cur_scene, screen_size.width(), screen_size.height(), this);

	m_outliner = new SceneOutliner(m_cur_scene, outliner_dock);
	outliner_dock->setWidget(m_outliner);
	addDockWidget(Qt::RightDockWidgetArea, outliner_dock);

	connect(m_outliner, &SceneOutliner::DeleteRequested, m_openGl, [this](const std::vector<uint32_t>& ids) {
		m_openGl->makeCurrent();

		m_cur_scene->DeleteObjects(ids);

		m_openGl->doneCurrent();
		m_openGl->update();
		});
	ConnectSceneSignals();

	// Actions
	connect(new_scene, &QAction::triggered, this, &MainWindow::NewScene);
	connect(import_model, &QAction::triggered, this, [this]() {
		QString file_path = QFileDialog::getOpenFileName(this, tr("Import model"), QDir::homePath(), tr("(*.obj)"));
		if (!file_path.isEmpty()) 
		{
			emit ImportModel(file_path.toStdString());
		}
		});
	connect(exit, &QAction::triggered, this, &MainWindow::close);
	connect(add_cube, &QAction::triggered, this, [this]() {
		emit PrimitiveCreateClicked("cube");
		});
	connect(add_sphere, &QAction::triggered, this, [this]() {
		emit PrimitiveCreateClicked("sphere");
		});
	connect(add_cylinder, &QAction::triggered, this, [this]() {
		emit PrimitiveCreateClicked("cylinder");
		});
	connect(add_plane, &QAction::triggered, this, [this]() {
		emit PrimitiveCreateClicked("plane");
		});
	connect(add_point_light, &QAction::triggered, this, [this]() {
		emit LightCreateClicked("point");
		});

	connect(this, &MainWindow::LightCreateClicked, m_openGl, &OpenGLWidget::CreateLight);
	connect(this, &MainWindow::PrimitiveCreateClicked, m_openGl, &OpenGLWidget::CreatePrimitive);
	connect(this, &MainWindow::ImportModel, m_openGl, &OpenGLWidget::ImportModel);

	resizeDocks({ outliner_dock }, { 300 }, Qt::Horizontal);

	setCentralWidget(m_openGl);
}

void MainWindow::NewScene() 
{
	m_openGl->makeCurrent();

	disconnect(m_cur_scene.get(), nullptr, m_outliner, nullptr);
	m_cur_scene = std::make_shared<Scene>();
	m_openGl->SetScene(m_cur_scene);
	m_outliner->SetScene(m_cur_scene);

	ConnectSceneSignals();

	m_openGl->doneCurrent();
	m_openGl->update();
}

void MainWindow::ConnectSceneSignals() 
{
	connect(m_cur_scene.get(), &Scene::ObjectAdded, m_outliner, &SceneOutliner::AddObject);
	connect(m_cur_scene.get(), &Scene::ObjectDeleted, m_outliner, &SceneOutliner::DeleteObject);
	connect(m_cur_scene.get(), &Scene::ObjectsDeleted, m_outliner, &SceneOutliner::DeleteObjects);
}
