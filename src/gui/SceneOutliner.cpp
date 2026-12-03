#include "SceneOutliner.h"

#include <QSize>
#include <QTreeWidgetItem>

SceneOutliner::SceneOutliner(std::shared_ptr<Scene> scene, QWidget* parent)
	: QWidget(parent), m_cur_scene(scene)
{
	m_tree = new QTreeWidget(this);

	m_tree->setHeaderHidden(true);
	m_tree->setRootIsDecorated(false); // no nested children yet
	m_tree->setSelectionMode(QAbstractItemView::ExtendedSelection);

	Rebuild();
}

void SceneOutliner::Rebuild() 
{
	m_tree->clear();
	for (const auto& obj : m_cur_scene->GetObjects()) 
	{
		auto* item = new QTreeWidgetItem(m_tree);
		item->setText(0, QString::fromUtf8(obj.GetName()));
	}
}

void SceneOutliner::AddObject(const SceneObject& obj) 
{
	auto* item = new QTreeWidgetItem(m_tree);
	item->setText(0, QString::fromUtf8(obj.GetName()));
	item->setData(0, Qt::UserRole, obj.Id());
}
