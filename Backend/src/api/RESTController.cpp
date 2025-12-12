#include "RESTController.hpp"
#include "../networking/HTTPHandler.hpp"

namespace snakegame {

RESTController::RESTController() {
}

RESTController::~RESTController() {
}

std::string RESTController::jsonResponse(const std::string& data, int status) {
    return data;
}

std::string RESTController::errorResponse(const std::string& error, int status) {
    return R"({"error": ")" + error + R"("})";
}

} // namespace snakegame

