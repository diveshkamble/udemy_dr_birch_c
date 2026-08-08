#include <ncurses.h>
#include <stdlib.h>
#include <stdbool.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof(a[0]))

// Static choices list for our deployment options
const char *choices[] = {
    "Docker Container: Web Server",
    "Docker Container: Database",
    "Docker Container: Redis Cache",
    "Docker Container: Nginx Proxy",
    "Docker Container: Log Stash"
};

/*
 * Function:    initialize_ncurses
 * Description: Powers up the ncurses environment, configures optimal terminal properties 
 *              for an interactive UI application, and ensures the keyboard input is set up.
 * Parameters:  None
 * Returns:     None
 */
void initialize_ncurses() {
    initscr();             // Starts ncurses mode and allocates memory for standard screens
    cbreak();              // Disables line buffering so key presses are sent immediately to the program
    noecho();              // Prevents characters typed by the user from automatically displaying on screen
    keypad(stdscr, TRUE);  // Enables capturing special keys like Arrow Keys and Function Keys on the main screen
    curs_set(0);           // Sets the cursor visibility: 0 hides the flashing block/line cursor entirely
}

/*
 * Function:    render_menu
 * Description: Clears the menu window, draws a solid box border around it with a custom top title, 
 *              and prints the list of selectable items. The currently selected row is inverted visually, 
 *              and each item displays its toggled checkmark state.
 * Parameters:
 *   - WINDOW *win:            Pointer to the specific window structure where the menu should be drawn.
 *   - const char *items[]:    An array of strings containing the label names of all choices.
 *   - bool checked_states[]:  An array of booleans tracking whether each specific index is checked (true) or not.
 *   - int total_items:        The integer size/length of the items array.
 *   - int active_row:         The index integer of the row the user is currently hovering over.
 * Returns:     None
 */
void render_menu(WINDOW *win, const char *items[], bool checked_states[], int total_items, int active_row) {
    // Completely wipe the window structure's internal memory buffer
    wclear(win);
    
    // Draw a box border around the edges of the window. 
    // Passing 0 for the vertical/horizontal parameters tells ncurses to use default lines.
    box(win, 0, 0);
    
    // Print a title header right into the top border string line (row 0, starting at col 2)
    mvwprintw(win, 0, 2, " Select Services to Deploy ");

    // Loop through every available option string and print it inside the boxed window
    for (int i = 0; i < total_items; i++) {
        // If this option is what the user is currently hovering over, turn on visual inversion
        if (i == active_row) {
            wattron(win, A_REVERSE); 
        }

        // Print the checkbox and string text. 
        // We shift the print coordinate down by 2 rows and right by 3 spaces to avoid breaking the borders.
        mvwprintw(win, i + 2, 3, "%s %s", checked_states[i] ? "[X]" : "[ ]", items[i]);

        // Turn off visual inversion so the subsequent loop rows print out normally
        if (i == active_row) {
            wattroff(win, A_REVERSE);
        }
    }
}

/*
 * Function:    show_results
 * Description: Wipes the primary full screen terminal canvas, displays a summarized list 
 *              of all options that were checked by the user, and waits for a single keypress before ending.
 * Parameters:
 *   - const char *items[]:    An array of strings containing the label names of all choices.
 *   - bool checked_states[]:  An array of booleans representing which items were checked.
 *   - int total_items:        The integer size/length of the items array.
 * Returns:     None
 */
void show_results(const char *items[], bool checked_states[], int total_items) {
    // Clear the main structural background screen (stdscr)
    clear();
    
    // Print a header title onto the default screen coordinate (row 2, col 2)
    mvprintw(2, 2, "Deployment Targets Confirmed:");
    
    int print_row = 4; // Start listing individual checked items starting at row 4
    for (int i = 0; i < total_items; i++) {
        // If the current element's tracking boolean is true, print it out
        if (checked_states[i]) {
            mvprintw(print_row++, 4, "- %s", items[i]);
        }
    }
    
    // If our print tracker didn't advance, it means absolutely nothing was toggled true
    if (print_row == 4) {
        mvprintw(print_row, 4, "No services selected.");
    }

    // Display instructional baseline exit text
    mvprintw(LINES - 2, 2, "Press any key to exit...");
    
    // Refresh the master screen layout to project all internal character buffer mutations onto the terminal
    refresh();
    
    // Standby block waiting for any generic keypress before letting execution drop down
    getch();
}

int main() {
    int n_choices = ARRAY_SIZE(choices);
    
    // Instantiate and clear an array of booleans to track individual checked items
    bool checked[n_choices];
    for (int i = 0; i < n_choices; i++) {
        checked[i] = false;
    }

    int current_selection = 0;
    int input_char;

    // Trigger terminal system settings initialization function
    initialize_ncurses();

    // Instantiate a standalone nested window region to group our UI checklist component safely
    // Height: 9 rows, Width: 50 cols, Positioned at start coordinates y: 2, x: 2
    WINDOW *menu_win = newwin(9, 50, 2, 2);
    
    // Enable keypad input tracking (Arrow keys) directly inside our subwindow canvas context
    keypad(menu_win, TRUE);

    // Core application interactivity loop execution
    while (1) {
        // Call UI render component function to update the list state and highlight bar
        render_menu(menu_win, choices, checked, n_choices, current_selection);

        // Print basic operational static command helper hints onto the foundational background screen
        mvprintw(LINES - 3, 2, "Use Up/Down Arrows to navigate.");
        mvprintw(LINES - 2, 2, "Press SPACEBAR to toggle checkboxes. Press ENTER to confirm.");
        
        // Refresh master screen layers, then refresh the menu subwindow explicitly to cleanly update changes
        refresh();
        wrefresh(menu_win);

        // Await input block specifically from our configured interactive menu window canvas
        input_char = wgetch(menu_win);
        
        // Check if the user pressed the Enter Key ('\n' newline feed) to submit choices
        if (input_char == '\n') {
            break; 
        }

        switch (input_char) {
            case KEY_UP:
                current_selection--;
                if (current_selection < 0) {
                    current_selection = n_choices - 1; // Loop cursor back around to the bottom item
                }
                break;
            case KEY_DOWN:
                current_selection++;
                if (current_selection >= n_choices) {
                    current_selection = 0; // Loop cursor back around to the top item
                }
                break;
            case ' ': // Spacebar key hit: toggle the state inversion of the selected array index
                checked[current_selection] = !checked[current_selection];
                break;
        }
    }

    // Process summary results screen view
    show_results(choices, checked, n_choices);

    // Destructural Cleanup: Safely release allocated window object memory references
    delwin(menu_win);
    
    // Restore default system terminal properties, flush buffers, and terminate screen context cleanly
    endwin();
    
    return 0;
}