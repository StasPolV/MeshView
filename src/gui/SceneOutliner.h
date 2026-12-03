#pragma once

#include <QWidget>
#include <QTreeWidget>
#include "../scene/Scene.h"

class SceneOutliner : public QWidget 
{
public slots:
	void AddObject(const SceneObject& obj);

public:
	SceneOutliner(std::shared_ptr<Scene> scene, QWidget* parent = nullptr);
	void Rebuild();

private:
	std::shared_ptr<Scene> m_cur_scene;
	QTreeWidget* m_tree;
};
