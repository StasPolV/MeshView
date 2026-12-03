#pragma once

#include <QWidget>
#include "../scene/Scene.h"

class SceneOutliner : public QWidget 
{
public:
	SceneOutliner(std::shared_ptr<Scene> scene, QWidget* parent = nullptr);

private:
	std::shared_ptr<Scene> m_cur_scene;
};
