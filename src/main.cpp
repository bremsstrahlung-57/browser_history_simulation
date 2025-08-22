#include "../include/history.hpp"
#include <iostream>
#include <memory>
#include <string>

#include "ftxui/component/captured_mouse.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/component_options.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/util/ref.hpp"

int main(int argc, char** argv) {

    using namespace ftxui;

    std::string URL;

    Component input_url = Input(&URL, "URL");

    auto component = Container::Vertical({
        input_url,
    });
    auto renderer = Renderer(component, [&] {
        return vbox({
                   hbox(text(" URL : "), input_url->Render()),
                   separator(),
                   text("Website you want to visit - " + URL),
               })
            | border;
    });

    auto screen = ScreenInteractive::TerminalOutput();
    screen.Loop(renderer);

    // XOR_LINKED_LIST browser_history;

    // browser_history.visit("google.com");
    // browser_history.visit("wikipedia.org");
    // browser_history.visit("github.com");

    // browser_history.print_history();
    // std::cout << "Current page: " << browser_history.current_url() << std::endl
    //           << std::endl;

    // browser_history.back(); // Go to wikipedia.org
    // browser_history.back(); // Go to google.com
    // browser_history.forward(); // Go back to wikipedia.org

    // browser_history.print_history();
    // std::cout << "Current page: " << browser_history.current_url() << std::endl
    //           << std::endl;

    // // This is the key test. Visiting a new site should delete the forward history ("github.com")
    // browser_history.visit("stackoverflow.com");

    // browser_history.print_history();
    // std::cout << "Current page: " << browser_history.current_url() << std::endl
    //           << std::endl;

    // browser_history.forward(); // Should fail

    // std::cout << "\nProgram finished. Destructor will now clean up remaining nodes.\n";

    return 0;
}