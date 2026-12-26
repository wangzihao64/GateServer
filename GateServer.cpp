#include <iostream>
#include <json/json.h>
#include <json/value.h>
#include <json/reader.h>
#include "CServer.h"
#include "ConfigMgr.h"
int main(){
    ConfigMgr gCfgMgr;
    std::string gate_port_str = gCfgMgr["GateServer"]["Port"];
    unsigned short gate_port = std::stoi(gate_port_str.c_str());
    try{
        unsigned short port = static_cast<unsigned short>(10001);
        net::io_context ioc{1};
        boost::asio::signal_set signals(ioc, SIGINT, SIGTERM);
        signals.async_wait([&ioc](const boost::system::error_code &error,int signal_number){
            if(error){
                std::cout << "signal error is " << error.message() << std::endl;
                return;
            }
            ioc.stop();
        });
        std::make_shared<CServer>(ioc,port)->Start();
        std::cout << "GateServer start success,listen port is " << port << std::endl;
        ioc.run();
    }catch(std::exception const& e){
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}