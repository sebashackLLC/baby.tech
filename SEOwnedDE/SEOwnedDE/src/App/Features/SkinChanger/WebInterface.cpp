#include "WebInterface.h"
#include "SkinChanger.h"

#include <Windows.h>
#include <format>
#include <fstream>
#include <nlohmann/json.hpp>

std::string GetIndexResource()
{
	std::vector<std::string> paths = {
		"index.html",
		"skins/index.html",
		"seownedde/index.html",
		"C:\\Users\\imina\\Desktop\\a\\SEOwnedDE-x64\\funandnonecheat\\source code\\resources\\index.html"
	};

	for (const auto& path : paths)
	{
		std::ifstream file(path);
		if (file.good())
		{
			return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
		}
	}

	return "<h1>index.html not found! Please place index.html in your game directory or skins folder.</h1>";
}

int StupidFloatToInt(float desiredValue);

void CWebInterface::Init()
{
	if (!m_Server)
		m_Server = std::make_shared<httplib::Server>();

	m_WebContent = GetIndexResource();

	m_Server->Get("/", [&](const httplib::Request& req, httplib::Response& res)
				  {
					  res.set_content(m_WebContent, "text/html");
				  });

	m_Server->Get("/remove", [&](const httplib::Request& req, httplib::Response& res)
				  {
					  std::string strIndex = req.get_param_value("index");
					  std::string strAttribute = req.get_param_value("attribute");

					  if (strIndex.empty() || strAttribute.empty())
					  {
						  res.set_content("Invalid request", "text/plain");
						  return;
					  }

					  int index = std::stoi(strIndex);

					  g_SkinChanger.RemoveAttribute(index, strAttribute);
					  res.set_content("{}", "application/json");
				  });

	m_Server->Get("/update", [&](const httplib::Request& req, httplib::Response& res)
				  {
					  std::string strIndex = req.get_param_value("index");
					  std::string strAttribute = req.get_param_value("attribute");
					  std::string strValue = req.get_param_value("value");

					  if (strIndex.empty() || strAttribute.empty() || strValue.empty())
					  {
						  res.set_content("Invalid request", "text/plain");
						  return;
					  }

					  int index = std::stoi(strIndex);
					  float value = std::stof(strValue);

					  g_SkinChanger.SetAttribute(index, strAttribute, value);
					  res.set_content("{}", "application/json");
				  });

	m_Server->Get("/save", [&](const httplib::Request& req, httplib::Response& res)
				  {
					  g_SkinChanger.Save();
					  res.set_content("{}", "text/plain");
				  });

	m_Server->Get("/load", [&](const httplib::Request& req, httplib::Response& res)
				  {
					  g_SkinChanger.Load();
					  res.set_content("{}", "text/plain");
				  });

	m_Server->Get("/weaponIndex", [&](const httplib::Request& req, httplib::Response& res)
				  {
					  res.set_content(std::format("{}", g_SkinChanger.GetWeaponIndex()), "text/plain");
				  });

	m_Server->Get("/getForIndex", [&](const httplib::Request& req, httplib::Response& res)
				  {
					  std::string strIndex = req.get_param_value("index");
					  auto intIndex = std::stoi(strIndex);

					  const auto& weaponAttributes = g_SkinChanger.GetSkinInfo(intIndex);

					  if (weaponAttributes.m_Attributes.size() == 0)
					  {
						  res.set_content("{}", "application/json");
						  return;
					  }

					  nlohmann::json json;
					  for (auto& attribute : weaponAttributes.m_Attributes)
					  {
						  float val = attribute.attributeValue;

						  if (attribute.attributeIndex == attributes::paintkit_proto_def_index)
						  {
							  val = static_cast<float>(StupidFloatToInt(val));
						  }

						  json[std::format("{}", static_cast<int>(attribute.attributeIndex))] = val;
					  }

					  res.set_content(json.dump(), "application/json");
				  });

	if (!m_ServerThread)
	{
		m_ServerThread = std::make_unique<std::thread>([&]()
													   {
														   m_Server->listen("localhost", 4077);
													   });

		m_ServerThread->detach();
	}
}

void CWebInterface::Stop()
{
	if (m_Server)
		m_Server->stop();

	if (m_ServerThread && m_ServerThread->joinable())
		m_ServerThread->join();
}
