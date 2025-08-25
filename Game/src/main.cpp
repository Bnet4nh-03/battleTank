#include "Game.hpp"
#include <iostream>

int main() {
    try {
        std::cout << "Starting Battle City Game..." << std::endl;
        
        Game game;
        if (!game.initialize()) {
            std::cerr << "Failed to initialize game!" << std::endl;
            return -1;
        }
        
        std::cout << "Game initialized successfully!" << std::endl;
        game.run();
        
        game.cleanup();
        std::cout << "Game ended successfully!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Exception occurred: " << e.what() << std::endl;
        return -1;
    } catch (...) {
        std::cerr << "Unknown exception occurred!" << std::endl;
        return -1;
    }
    
    return 0;
}
