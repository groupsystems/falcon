#include "router.hpp"
#include "json.hpp"

int main() {
    Router router;

    router.get("/hello", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content("Hello, World!", "text/plain");
    });

    router.post("/echo", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content(req.body, "text/plain");
    });

    router.get("/health", [](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json health_status = {
            {"status", "ok"},
            {"uptime", 12345}
        };
        res.set_content(health_status.dump(), "application/json");
    });

    router.get("/about", [](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json about_info = {
            {"name", "My HTTP Server"},
            {"version", "1.0.0"},
            {"description", "Portfolio project"}
        };
        res.set_content(about_info.dump(), "application/json");
    });

    router.get("/projects", [](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json projects = {
            {"projects", nlohmann::json::array({
                {
                    {"name", "Project 1"},
                    {"description", "Description of Project 1"},
                    {"url", "https://example.com/project1"}
                },
                {
                    {"name", "Project 2"},
                    {"description", "Description of Project 2"},
                    {"url", "https://example.com/project2"}
                }
            })}
        };
        res.set_content(projects.dump(), "application/json");
    });

    router.post("/contact", [](const httplib::Request& req, httplib::Response& res) {
        try {
            nlohmann::json contact_info = nlohmann::json::parse(req.body);

            if (!contact_info.is_object()
                || !contact_info.contains("name")
                || !contact_info.contains("email")
                || !contact_info.contains("message")
                || !contact_info["name"].is_string()
                || !contact_info["email"].is_string()
                || !contact_info["message"].is_string()) {
                res.status = 400;
                res.set_content(R"({"error":"name, email and message are required"})", "application/json");
                return;
            }

            std::string name = contact_info["name"].get<std::string>();
            std::string email = contact_info["email"].get<std::string>();
            std::string message = contact_info["message"].get<std::string>();

            if (name.empty() || email.empty() || message.empty()) {
                res.status = 400;
                res.set_content(R"({"error":"contact fields cannot be empty"})", "application/json");
                return;
            }

            nlohmann::json response = {
                {"status", "received"},
                {"name", name},
                {"email", email}
            };

            res.status = 201;
            res.set_content(response.dump(), "application/json");
        } catch (const nlohmann::json::parse_error&) {
            res.status = 400;
            res.set_content(R"({"error":"invalid JSON"})", "application/json");
        }

    });

    router.start("localhost", 8080);

    return 0;
}
