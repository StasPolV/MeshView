#pragma once

#include "../renderer/Renderer.h"
#include "../scene/Camera.h"
#include "../scene/Scene.h"
#include "../scene/FPSCameraController.h"
#include "../resources/TextureManager.h"
#include <QOpenGLWidget>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QFocusEvent>
#include <QWheelEvent>
#include <QElapsedTimer>

#include <memory>
#include <set>


struct ScreenSize 
{
	float width;
	float height;
};

class OpenGLWidget : public QOpenGLWidget
{
	Q_OBJECT

public slots:
	void ImportModel(const std::string& file_path);
	void CreatePrimitive(const std::string& prim_type);
	void CreateLight(const std::string& light_type);

public:
	OpenGLWidget(std::shared_ptr<Scene> scene, float screen_width, float screen_height, QWidget* parent = nullptr);

	void SetScene(std::shared_ptr<Scene> new_scene);

protected:
	void initializeGL() override;
	void resizeGL(int w, int h) override;
	void paintGL() override;

	void keyPressEvent(QKeyEvent* event) override;
	void keyReleaseEvent(QKeyEvent* event) override;

	void mouseMoveEvent(QMouseEvent* event) override;
	void wheelEvent(QWheelEvent* event) override;

	void focusOutEvent(QFocusEvent* event) override;
	void focusInEvent(QFocusEvent* event) override;

private:
	void ProcessInput();

	std::unique_ptr<Renderer> m_renderer;
	std::unique_ptr<Camera> m_camera;
	std::shared_ptr<Scene> m_cur_scene;
	std::unique_ptr<TextureManager> m_texture_manager;

	std::unique_ptr<FPSCameraController> m_fps_controller;
	CameraController* m_active_controller = nullptr;

	ScreenSize m_screen_size;

	float m_delta_time;
	QElapsedTimer m_timer;

	std::set<int> m_pressed_keys;
};
