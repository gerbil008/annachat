#include <httplib.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <string_ops.h>

#define error "👎"
#define sucess "👍"
#define forbidden "💀"
#define activefile "active.json"
#define expirate_min 20

using json = nlohmann::json;


std::string register_client(const httplib::Request& req){
    json j = json::parse(read_file(activefile));
    j[req.remote_addr] = {{"username",req.get_param_value("username")},{"expi",expirate_min}};
    write_file(activefile, j.dump(4));
    log("Registerd client with ip: "+req.remote_addr);
    return sucess;
}

std::string unregister_client(const httplib::Request& req){
    json j = json::parse(read_file(activefile));
    j.erase(req.remote_addr);
    write_file(activefile, j.dump(4));
    log("Unregisterd client with ip: "+req.remote_addr);
    return sucess;
}

std::string list(const httplib::Request& req){
    std::string ret;
    json j = json::parse(read_file(activefile));
    for(auto i : j){
        ret += i["name"] +"%";
    }
    ret = strip_last(ret, '%');
    log("List send to: "+req.remote_addr);
    return ret;
}

std::string get_ip(std::string name, const httplib::Request& req){
    
}

int main() {
        
    if (std::filesystem::exists(activefile)) {
        std::ofstream file(activefile); 
        file << "{}";
        file.close();
    }

    httplib::Server svr;

    // einfacher GET Handler
    svr.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content("Hello from C++ HTTP server!👍\n", "text/plain");
    });

    svr.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content("Hello from C++ HTTP server!\n", "text/plain");
    });

    // echo POST
    svr.Post("/echo", [](const httplib::Request& req, httplib::Response& res) {
        // request body zurückgeben
        res.set_content("Got POST body:\n" + req.body + "\n", "text/plain");
    });

    svr.Get("/register", [](const httplib::Request& req, httplib::Response& res) { //add ip to json
        res.set_content(register_client(req), "text/plain");
    });

    svr.Get("/unregister", [](const httplib::Request& req, httplib::Response& res) { //deletes ip from json
        res.set_content(unregister_client(req), "text/plain");
    });

    svr.Get("/list", [](const httplib::Request& req, httplib::Response& res) { // list names
        res.set_content(list(req), "text/plain");
    });

    svr.Post("/get", [](const httplib::Request& req, httplib::Response& res) { //gets name and sends ip
        // request body zurückgeben
        res.set_content("Got POST body:\n" + req.body + "\n", "text/plain");
    });

    // ein Beispiel mit Query-Parameter
    svr.Get("/add", [](const httplib::Request& req, httplib::Response& res) {
        auto a = req.get_param_value("a");
        auto b = req.get_param_value("b");
        res.set_content("Received a=" + a + " b=" + b + "\n", "text/plain");
    });

    std::cout << "Listening on http://0.0.0.0:8080\n";
    svr.listen("0.0.0.0", 8080);
    return 0;
}
