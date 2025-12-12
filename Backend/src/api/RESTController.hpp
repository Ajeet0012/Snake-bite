#pragma once

#include "../networking/HTTPHandler.hpp"
#include <string>
#include <functional>

namespace snakegame {

/**
 * RESTController - Base class for REST API controllers
 */
class RESTController {
public:
    RESTController();
    virtual ~RESTController();

    virtual void registerRoutes(class HTTPHandler& handler) = 0;

protected:
    std::string jsonResponse(const std::string& data, int status = 200);
    std::string errorResponse(const std::string& error, int status = 400);
};

} // namespace snakegame

