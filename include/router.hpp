#include "httplib.h"

class Router {
public:
    void get(const std::string& path, const httplib::Server::Handler& handler);
    void post(const std::string& path, const httplib::Server::Handler& handler);
    void put(const std::string& path, const httplib::Server::Handler& handler);
    void del(const std::string& path, const httplib::Server::Handler& handler);
    void start(const std::string& host, int port);
    

private:
    httplib::Server server_;
};





