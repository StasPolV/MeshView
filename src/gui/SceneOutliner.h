#pragma once

#include <QWidget>
#include <QTreeWidget>
#include "../scene/Scene.h"

class SceneOutliner : public QWidget 
{
	Q_OBJECT
signals:
	void DeleteRequested(std::vector<uint32_t> ids);

public slots:
	void AddObject(const SceneObject& obj);
	void DeleteObject(uint32_t id);
	void DeleteObjects(const std::vector<uint32_t>& ids);

	void SetScene(std::shared_ptr<Scene> new_scene);

public:
	SceneOutliner(std::shared_ptr<Scene> scene, QWidget* parent = nullptr);
	void Rebuild();

private:
	std::shared_ptr<Scene> m_cur_scene;
	QTreeWidget* m_tree;
};
