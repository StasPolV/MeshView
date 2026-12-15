#include "SceneOutliner.h"

#include <QSize>
#include <QTreeWidgetItem>
#include <QVBoxLayout>
#include <QShortcut>

#include <algorithm>

SceneOutliner::SceneOutliner(std::shared_ptr<Scene> scene, QWidget* parent)
	: QWidget(parent), m_cur_scene(scene)
{
	m_tree = new QTreeWidget(this);

	m_tree->setHeaderHidden(true);
	m_tree->setRootIsDecorated(false); // no nested children yet
	m_tree->setSelectionMode(QAbstractItemView::ExtendedSelection);

	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->setContentsMargins(0, 0, 0, 0);
	layout->addWidget(m_tree);

	QShortcut* delete_shortcut = new QShortcut(QKeySequence(Qt::Key_Delete), m_tree);
	delete_shortcut->setContext(Qt::WidgetShortcut);
	delete_shortcut->setAutoRepeat(false);
	connect(delete_shortcut, &QShortcut::activated, this, [this]() {
			auto items = m_tree->selectedItems();
			std::vector<uint32_t> delete_ids;
			for (auto* item : items) 
			{
				bool ok = false;
				if (!item || !item->isSelected()) 
				{
					continue;
				}

				uint32_t id = item->data(0, Qt::UserRole).toUInt(&ok);

				if (ok) 
				{
					delete_ids.push_back(id);
				}
			}

			if (!delete_ids.empty()) 
			{
				emit DeleteRequested(delete_ids);
			}
		});

	setLayout(layout);

	Rebuild();
}

void SceneOutliner::Rebuild() 
{
	m_tree->clear();
	for (const auto& obj : m_cur_scene->GetObjects()) 
	{
		AddObject(*obj);
	}
}

void SceneOutliner::AddObject(const SceneObject& obj) 
{
	auto* item = new QTreeWidgetItem(m_tree);
	item->setText(0, QString::fromUtf8(obj.GetName()));
	item->setData(0, Qt::UserRole, obj.Id());
}

void SceneOutliner::DeleteObject(uint32_t id) 
{
	for (int i = 0; i < m_tree->topLevelItemCount(); ++i) 
	{
		auto* item = m_tree->topLevelItem(i);

		if (item->data(0, Qt::UserRole).toUInt() == id) 
		{
			delete item;
			return;
		}
	}
}

void SceneOutliner::DeleteObjects(const std::vector<uint32_t>& ids) 
{
	for (const auto id : ids) 
	{
		DeleteObject(id);
	}
}

void SceneOutliner::SetScene(std::shared_ptr<Scene> new_scene) 
{
	m_cur_scene = std::move(new_scene);
	Rebuild();
}
