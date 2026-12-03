#include "SceneOutliner.h"

#include <QSize>

SceneOutliner::SceneOutliner(std::shared_ptr<Scene> scene, QWidget* parent)
	: QWidget(parent), m_cur_scene(scene)
{
}
