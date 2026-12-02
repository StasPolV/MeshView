#pragma once

#include "../core/ResourceCache.h"
#include "../renderer/Texture.h"

#include <memory>

class TextureManager
{
public:
	std::shared_ptr<Texture> Load(const std::string& path, GLint wrap_s = GL_REPEAT, GLint wrap_t = GL_REPEAT, 
		GLint mag_filter = GL_NEAREST, GLint min_filter = GL_NEAREST_MIPMAP_NEAREST);

	void Clear();

private:
	ResourceCache<std::string, Texture> m_cache;
};
