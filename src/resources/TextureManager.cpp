#include "TextureManager.h"

std::shared_ptr<Texture> TextureManager::Load(const std::string& path, GLint wrap_s, GLint wrap_t, GLint mag_filter, GLint min_filter)
{
	if (auto texture = m_cache.Get(path)) 
	{
		return texture;
	}

	auto texture = std::make_shared<Texture>(path, wrap_s, wrap_t, mag_filter, min_filter);
	m_cache.Add(path, texture);

	return texture;
}

void TextureManager::Clear() 
{
	m_cache.Clear();
}
