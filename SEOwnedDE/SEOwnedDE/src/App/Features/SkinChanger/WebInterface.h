#pragma once

#include <string>
#include <vector>
#include <memory>
#include <thread>
#include <httplib.hpp>

class CWebInterface
{
private:
    std::string m_WebContent;
    std::shared_ptr<httplib::Server> m_Server;
    std::unique_ptr<std::thread> m_ServerThread;

    using ColorText = std::pair<std::string, std::string>;
    std::vector<ColorText> m_Log;

public:
    inline void AddLog(const std::string& text, const std::string& color = "white")
    {
        m_Log.emplace_back(std::make_pair(text, color));
    }

    void Init();
    void Stop();
};

inline CWebInterface g_WebInterface;
