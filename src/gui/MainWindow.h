#pragma once

#include "OpenGLWidget.h"
#include <QMainWindow>
#include <QObject>
#include <memory>

#include "../scene/Scene.h"

class SceneOutliner;

class MainWindow : public QMainWindow 
{
public:
	MainWindow(QWidget* parent = nullptr);

private:
	void ConnectSceneSignals();
	void NewScene();

	OpenGLWidget* m_openGl;

	std::shared_ptr<Scene> m_cur_scene;
	SceneOutliner* m_outliner;
};
