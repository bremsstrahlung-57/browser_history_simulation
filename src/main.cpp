#include "../include/history.hpp"
#include <iostream>
#include <string>

#include "ftxui/component/captured_mouse.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/component_options.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/canvas.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/dom/linear_gradient.hpp"
#include "ftxui/screen/color.hpp"
#include "ftxui/util/ref.hpp"

using namespace ftxui;

ButtonOption ButtonStyle() {
    auto option = ButtonOption::Animated();
    option.transform = [](const EntryState& s) {
        auto element = text(s.label);
        if (s.focused) {
            element |= bold;
        }
        return element | center | borderEmpty | flex;
    };
    return option;
}

void test(XOR_LINKED_LIST& browser_history, bool do_test);

int main(int argc, char** argv) {
    XOR_LINKED_LIST browser_history;
    test(browser_history, false);

    std::string URL;
    auto action_visit = [&] { browser_history.visit(URL); };
    auto action_back = [&] { browser_history.back(); };
    auto action_forward = [&] { browser_history.forward(); };
    Component input_URL = Input(&URL, "URL");

    auto buttons = Container::Vertical({
                       input_URL,
                       Renderer([] { return separator(); }),
                       Container::Horizontal({
                           Button("Visit", action_visit, ButtonOption::Simple()),
                           Button("Back", action_back, ButtonOption::Simple()),
                           Button("Forward", action_forward, ButtonOption::Simple()),
                       }),
                   })
        | flex;

    auto component = Renderer(buttons, [&] {
        return vbox({
                   buttons->Render() | flex,
               })
            | flex | border;
    });

    auto screen = ScreenInteractive::FitComponent();
    screen.Loop(component);
    return 0;
}

void test(XOR_LINKED_LIST& browser_history, bool do_test) {
    if (do_test) {

        browser_history.visit("google.com");
        browser_history.visit("wikipedia.org");
        browser_history.visit("github.com");

        browser_history.print_history();
        std::cout << "Current page: " << browser_history.current_url() << std::endl
                  << std::endl;

        browser_history.back(); // Go to wikipedia.org
        browser_history.back(); // Go to google.com
        browser_history.forward(); // Go back to wikipedia.org

        browser_history.print_history();
        std::cout << "Current page: " << browser_history.current_url() << std::endl
                  << std::endl;

        // This is the key test. Visiting a new site should delete the forward history ("github.com")
        browser_history.visit("stackoverflow.com");

        browser_history.print_history();
        std::cout << "Current page: " << browser_history.current_url() << std::endl
                  << std::endl;

        browser_history.forward(); // Should fail
    }
    std::cout << "\nProgram finished. Destructor will now clean up remaining nodes.\n";
}