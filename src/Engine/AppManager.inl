template<typename T>
T* AppManager::GetAppInstance()
{
    for (auto app : m_apps)
    {
        if (auto res = dynamic_cast<T*>(app))
            return res;
    }
    return nullptr;
}