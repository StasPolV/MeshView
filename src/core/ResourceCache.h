#pragma once

#include <unordered_map>
#include <string>
#include <memory>

template <typename Key, typename T>
class ResourceCache 
{
public:
	using ResourcePtr = std::shared_ptr<T>;

	ResourcePtr Get(const Key& key) const 
	{
		auto it = m_cache.find(key);

		if (it != m_cache.end()) 
		{
			return it->second;
		}

		return nullptr;
	}

	bool Contains(const Key& key) const 
	{
		return m_cache.contains(key);
	}

	void Add(const Key& key, ResourcePtr res) 
	{
		m_cache.insert_or_assign(key, res);
	}

	void Remove(const Key& key) 
	{
		m_cache.erase(key);
	}

	void Clear() 
	{
		m_cache.clear();
	}

	std::size_t Size() const 
	{
		return m_cache.size();
	}

private:
	std::unordered_map<Key, ResourcePtr> m_cache;
};
