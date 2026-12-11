#include "router.hpp"

void Router::get(const std::string& path, const httplib::Server::Handler& handler) {
    server_.Get(path, handler);
}

void Router::post(const std::string& path, const httplib::Server::Handler& handler) {
    server_.Post(path, handler);
}

void Router::put(const std::string& path, const httplib::Server::Handler& handler) {
    server_.Put(path, handler);
}

void Router::del(const std::string& path, const httplib::Server::Handler& handler) {
    server_.Delete(path, handler);
}

void Router::start(const std::string& host, int port) {
    server_.set_error_handler([](const httplib::Request&, httplib::Response& res) {
        if (res.status == 404) {
            res.set_content("404 Not Found", "text/plain");
        } else if (res.status == 400) {
            res.set_content("400 Bad Request", "text/plain");
        } else {
            res.set_content("500 Internal Server Error", "text/plain");
        }
    });

    server_.set_exception_handler([](const httplib::Request&, httplib::Response& res,
                                     std::exception_ptr) {
        res.status = 500;
        res.set_content("500 Internal Server Error", "text/plain");
    });

    server_.listen(host.c_str(), port);
}
