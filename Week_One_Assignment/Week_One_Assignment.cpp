// Graphic Design Survey
// Weeks 1-4 by London Haynes.
// Week 06 changes by Youssef Safeh:
//   1. Fixed the 3 menu bugs from Issue #1.
//   2. Moved the code into functions.
//   3. Invalid input now asks again instead of ending the program.
//   4. Added console colors, a DesignerLevel enum, and a weekly flyer array.
// Week 07 changes by Youssef Safeh:
//   1. Added a DesignWeek struct that groups one week of flyer work.
//   2. The weekly int array is now an array of DesignWeek structs.
//   3. Added hours spent designing as a new input and income per hour as a new result.
// Week 08 changes by Youssef Safeh:
//   1. Added a DesignSurvey class. The survey answers are now private member variables.
//   2. The DesignWeek struct is now defined inside the class, and the array of
//      DesignWeek structs is a member variable of the class.
//   3. The functions are now member functions of the class, so they no longer need
//      long parameter lists to pass the survey data around.
//   4. main() creates one DesignSurvey object and calls its member functions.

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <windows.h>   // needed for SetConsoleTextAttribute (console colors)

using namespace std;

// Designer skill level, picked from the number of flyers and the price
enum DesignerLevel { BEGINNER, INTERMEDIATE, PRO };

// Named constants
const int WEEKS_IN_MONTH = 4;          // size of the array of DesignWeek structs
const int MAX_FLYERS_PER_WEEK = 100;
const double MAX_PRICE = 1000.00;
const double MAX_HOURS_PER_WEEK = 168.0;   // there are 168 hours in a week

const double MONTHLY_INCOME_GOAL = 250.00;   // goal is $250 a month
const int MAX_FLYERS_FOR_GOAL = 20;          // using 20 flyers or fewer

const int PRO_MIN_FLYERS = 20;
const double PRO_MIN_PRICE = 25.00;
const int INTERMEDIATE_MIN_FLYERS = 8;
const double INTERMEDIATE_MIN_PRICE = 15.00;

const int MENU_QUIT = 4;
const int LABEL_WIDTH = 30;

// Windows console color codes
const int NORMAL_COLOR = 7;     // light gray
const int TITLE_COLOR = 11;     // light aqua
const int MENU_COLOR = 14;      // yellow
const int GOOD_COLOR = 10;      // light green
const int ERROR_TEXT_COLOR = 12;  // light red

// One designer's survey: their answers, their weekly flyer work,
// and every function that collects, checks, calculates, or prints that data.
// Functions marked const only read the member variables and never change them.
class DesignSurvey
{
public:
    DesignSurvey();   // constructor: starts every member variable empty or at 0

    // Display functions that main() calls
    void displayBanner() const;
    void displayMenu() const;
    int getMenuChoice() const;

    // Collects all of the survey answers and stores them in the member variables
    void collectInput();

    // Calculations
    int calculateTotalFlyers() const;
    double calculateTotalHours() const;
    double calculateMonthlyIncome() const;
    double calculateIncomePerHour() const;
    DesignerLevel recommendLevel() const;

    // Output
    void displayReport() const;
    void displayRecommendation() const;
    void saveReport() const;

private:
    // One week of flyer work.
    // The struct is defined inside the class because only the class uses it.
    struct DesignWeek
    {
        int weekNumber;        // 1 to 4
        int flyersCreated;     // flyers finished that week
        double hoursWorked;    // hours spent designing that week
    };

    // Member variables (private, so only member functions can change them)
    string flyerType;
    string favoriteColor;
    double pricePerFlyer;
    DesignWeek designWeeks[WEEKS_IN_MONTH];   // array of structs, one per week

    // Helper functions used only inside the class
    void setConsoleColor(int colorCode) const;
    void showError(string message) const;
    string getTextInput(string prompt) const;
    double getPriceInput(string prompt) const;
    int getFlyerCountInput(string prompt) const;
    double getHoursInput(string prompt) const;
    void fillDesignWeek(DesignWeek& designWeek, int weekNumber);
    bool isValidText(string text) const;
    bool isValidWholeNumber(int number, int minValue, int maxValue) const;
    bool isValidPrice(double price) const;
    bool isValidHours(double hours) const;
    double calculateIncome(int flyers) const;
    string getSalesStatus() const;
    string getGoalStatus() const;
    string levelToString(DesignerLevel level) const;
};

int main()
{
    DesignSurvey survey;   // the one DesignSurvey object, declared locally
    int menuChoice = 0;

    cout << fixed << setprecision(2);

    survey.displayBanner();

    // Collect input (keeps asking until every answer is valid)
    survey.collectInput();

    // Show the menu at least once and repeat until the user quits
    do
    {
        survey.displayMenu();
        menuChoice = survey.getMenuChoice();

        switch (menuChoice)
        {
        case 1:
            survey.displayReport();
            break;

        case 2:
            survey.displayRecommendation();
            break;

        case 3:
            survey.saveReport();
            break;

        case 4:
            cout << "Thanks for using the survey!" << endl;
            break;
        }
    } while (menuChoice != MENU_QUIT);

    return 0;
}

// Constructor: runs automatically when the DesignSurvey object is created
DesignSurvey::DesignSurvey()
{
    flyerType = "";
    favoriteColor = "";
    pricePerFlyer = 0.0;

    for (int week = 0; week < WEEKS_IN_MONTH; week++)
    {
        designWeeks[week].weekNumber = week + 1;   // index 0 is Week 1
        designWeeks[week].flyersCreated = 0;
        designWeeks[week].hoursWorked = 0.0;
    }

    setConsoleColor(NORMAL_COLOR);
}

// Changes the color of the text printed after this call
void DesignSurvey::setConsoleColor(int colorCode) const
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(consoleHandle, colorCode);
}

// Prints the welcome banner
void DesignSurvey::displayBanner() const
{
    setConsoleColor(TITLE_COLOR);
    cout << "--------------------------------------------" << endl;
    cout << "Welcome to the Graphic Design Survey!" << endl;
    cout << "--------------------------------------------" << endl;
    setConsoleColor(NORMAL_COLOR);
}

// Asks every survey question and stores the answers in the member variables
void DesignSurvey::collectInput()
{
    flyerType = getTextInput("What type of flyers do you create? ");
    favoriteColor = getTextInput("What is your favorite design color? ");
    pricePerFlyer = getPriceInput("How much do you charge per flyer? Enter the price without a $: ");

    cout << "Enter your flyer work for each week this month." << endl;

    // Fills the array of structs, one week at a time
    for (int week = 0; week < WEEKS_IN_MONTH; week++)
    {
        fillDesignWeek(designWeeks[week], week + 1);   // index 0 is Week 1
    }
}

// Reads a full line of text (spaces allowed) until it is not empty
string DesignSurvey::getTextInput(string prompt) const
{
    string text;

    cout << prompt;
    getline(cin, text);

    while (!isValidText(text))
    {
        showError("Please enter at least one character.");
        cout << prompt;
        getline(cin, text);
    }

    return text;
}

// Reads a price until it is a number from 0 to MAX_PRICE
double DesignSurvey::getPriceInput(string prompt) const
{
    double price = 0.0;

    cout << prompt;
    cin >> price;

    while (!isValidPrice(price))
    {
        cin.clear();               // clear the fail state
        cin.ignore(10000, '\n');   // remove the bad input
        showError("Enter a price from 0 to 1000 without the $.");
        cout << prompt;
        cin >> price;
    }

    cin.ignore(10000, '\n');   // remove the newline left after the number
    return price;
}

// Reads a flyer count until it is a whole number from 0 to MAX_FLYERS_PER_WEEK
int DesignSurvey::getFlyerCountInput(string prompt) const
{
    int count = 0;

    cout << prompt;
    cin >> count;

    while (!isValidWholeNumber(count, 0, MAX_FLYERS_PER_WEEK))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        showError("Enter a whole number from 0 to 100.");
        cout << prompt;
        cin >> count;
    }

    cin.ignore(10000, '\n');
    return count;
}

// Reads hours worked until it is a number from 0 to MAX_HOURS_PER_WEEK
double DesignSurvey::getHoursInput(string prompt) const
{
    double hours = 0.0;

    cout << prompt;
    cin >> hours;

    while (!isValidHours(hours))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        showError("Enter a number of hours from 0 to 168.");
        cout << prompt;
        cin >> hours;
    }

    cin.ignore(10000, '\n');
    return hours;
}

// Fills one DesignWeek struct with the answers for that week.
// The & means designWeek is the actual struct in the array, not a copy.
void DesignSurvey::fillDesignWeek(DesignWeek& designWeek, int weekNumber)
{
    cout << "Week " << weekNumber << ":" << endl;

    designWeek.weekNumber = weekNumber;
    designWeek.flyersCreated = getFlyerCountInput("  Flyers created: ");
    designWeek.hoursWorked = getHoursInput("  Hours spent designing: ");

    // Flyers can't be finished in 0 hours, so ask for the hours again
    while (designWeek.flyersCreated > 0 && designWeek.hoursWorked == 0.0)
    {
        showError("You created flyers this week, so hours must be more than 0.");
        designWeek.hoursWorked = getHoursInput("  Hours spent designing: ");
    }
}

// Reads a menu choice until it is a whole number from 1 to 4
int DesignSurvey::getMenuChoice() const
{
    int choice = 0;

    cout << "Enter your choice: ";
    cin >> choice;

    while (!isValidWholeNumber(choice, 1, MENU_QUIT))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        showError("Enter a whole number from 1 to 4.");
        cout << "Enter your choice: ";
        cin >> choice;
    }

    cin.ignore(10000, '\n');
    return choice;
}

// Text is valid if it is not empty
bool DesignSurvey::isValidText(string text) const
{
    return text.length() > 0;
}

// A whole number is valid if cin read it, it is in range, and nothing else was typed
bool DesignSurvey::isValidWholeNumber(int number, int minValue, int maxValue) const
{
    if (!cin)
    {
        return false;
    }

    return number >= minValue && number <= maxValue && cin.peek() == '\n';
}

// A price is valid if cin read it, it is from 0 to MAX_PRICE, and nothing else was typed
bool DesignSurvey::isValidPrice(double price) const
{
    if (!cin)
    {
        return false;
    }

    return price >= 0.0 && price <= MAX_PRICE && cin.peek() == '\n';
}

// Hours are valid if cin read them, they are from 0 to MAX_HOURS_PER_WEEK, and nothing else was typed
bool DesignSurvey::isValidHours(double hours) const
{
    if (!cin)
    {
        return false;
    }

    return hours >= 0.0 && hours <= MAX_HOURS_PER_WEEK && cin.peek() == '\n';
}

// Prints an error message in red
void DesignSurvey::showError(string message) const
{
    setConsoleColor(ERROR_TEXT_COLOR);
    cout << "Invalid input. " << message << endl;
    setConsoleColor(NORMAL_COLOR);
}

// Adds up the flyersCreated member of every struct in the array
int DesignSurvey::calculateTotalFlyers() const
{
    int total = 0;

    for (int week = 0; week < WEEKS_IN_MONTH; week++)
    {
        total = total + designWeeks[week].flyersCreated;
    }

    return total;
}

// Adds up the hoursWorked member of every struct in the array
double DesignSurvey::calculateTotalHours() const
{
    double total = 0.0;

    for (int week = 0; week < WEEKS_IN_MONTH; week++)
    {
        total = total + designWeeks[week].hoursWorked;
    }

    return total;
}

// Income for a number of flyers at this designer's price
double DesignSurvey::calculateIncome(int flyers) const
{
    return flyers * pricePerFlyer;
}

// Income for all the flyers created this month
double DesignSurvey::calculateMonthlyIncome() const
{
    return calculateIncome(calculateTotalFlyers());
}

// Income earned for each hour of design work.
// Returns 0 when no hours were worked so the program never divides by zero.
double DesignSurvey::calculateIncomePerHour() const
{
    double totalHours = calculateTotalHours();

    if (totalHours > 0.0)
    {
        return calculateMonthlyIncome() / totalHours;
    }
    else
    {
        return 0.0;
    }
}

// Paid work requires at least one flyer and a price above zero
string DesignSurvey::getSalesStatus() const
{
    if (calculateTotalFlyers() > 0 && pricePerFlyer > 0.0)
    {
        return "Paid flyer work";
    }
    else
    {
        return "No paid flyer work";
    }
}

// The goal is met when income is at least $250 and flyers are 20 or fewer
string DesignSurvey::getGoalStatus() const
{
    if (calculateMonthlyIncome() >= MONTHLY_INCOME_GOAL && calculateTotalFlyers() <= MAX_FLYERS_FOR_GOAL)
    {
        return "Goal met";
    }
    else
    {
        return "Goal not met";
    }
}

// Picks a designer level from the monthly flyers and the price
DesignerLevel DesignSurvey::recommendLevel() const
{
    int totalFlyers = calculateTotalFlyers();
    DesignerLevel level = BEGINNER;

    if (totalFlyers >= PRO_MIN_FLYERS && pricePerFlyer >= PRO_MIN_PRICE)
    {
        level = PRO;
    }
    else if (totalFlyers >= INTERMEDIATE_MIN_FLYERS || pricePerFlyer >= INTERMEDIATE_MIN_PRICE)
    {
        level = INTERMEDIATE;
    }
    else
    {
        level = BEGINNER;
    }

    return level;
}

// Converts the enum value to text
string DesignSurvey::levelToString(DesignerLevel level) const
{
    switch (level)
    {
    case BEGINNER:
        return "Beginner";
    case INTERMEDIATE:
        return "Intermediate";
    case PRO:
        return "Pro";
    default:
        return "Unknown";
    }
}

// Prints the recommended level in a different color for each level
void DesignSurvey::displayRecommendation() const
{
    switch (recommendLevel())
    {
    case BEGINNER:
        setConsoleColor(MENU_COLOR);
        cout << "Recommended level: Beginner" << endl;
        cout << "To reach Intermediate, create " << INTERMEDIATE_MIN_FLYERS
            << " flyers a month or charge $" << INTERMEDIATE_MIN_PRICE << " or more." << endl;
        break;

    case INTERMEDIATE:
        setConsoleColor(TITLE_COLOR);
        cout << "Recommended level: Intermediate" << endl;
        cout << "To reach Pro, create " << PRO_MIN_FLYERS
            << " flyers a month and charge $" << PRO_MIN_PRICE << " or more." << endl;
        break;

    case PRO:
        setConsoleColor(GOOD_COLOR);
        cout << "Recommended level: Pro" << endl;
        break;
    }

    setConsoleColor(NORMAL_COLOR);
}

// Prints the menu
void DesignSurvey::displayMenu() const
{
    setConsoleColor(MENU_COLOR);
    cout << endl;
    cout << "Choose an option:" << endl;
    cout << "1. View report" << endl;
    cout << "2. Recommend designer level" << endl;
    cout << "3. Save report to report.txt" << endl;
    cout << "4. Quit" << endl;
    setConsoleColor(NORMAL_COLOR);
}

// Prints the summary table on the screen
void DesignSurvey::displayReport() const
{
    int totalFlyers = calculateTotalFlyers();
    double totalHours = calculateTotalHours();
    double monthlyIncome = calculateMonthlyIncome();

    setConsoleColor(TITLE_COLOR);
    cout << endl;
    cout << "Graphic Design Summary" << endl;
    cout << "--------------------------------------------" << endl;
    setConsoleColor(NORMAL_COLOR);

    cout << left << setw(LABEL_WIDTH) << "Flyer type:" << flyerType << endl;
    cout << setw(LABEL_WIDTH) << "Favorite color:" << favoriteColor << endl;
    cout << setw(LABEL_WIDTH) << "Price per flyer ($):" << pricePerFlyer << endl;
    cout << endl;

    // One row for each DesignWeek struct in the array
    cout << left << setw(12) << "Week" << right << setw(10) << "Flyers"
        << setw(10) << "Hours" << setw(14) << "Income ($)" << endl;
    for (int week = 0; week < WEEKS_IN_MONTH; week++)
    {
        cout << "Week " << left << setw(7) << designWeeks[week].weekNumber
            << right << setw(10) << designWeeks[week].flyersCreated
            << setw(10) << designWeeks[week].hoursWorked
            << setw(14) << calculateIncome(designWeeks[week].flyersCreated) << endl;
    }
    cout << endl;

    cout << left << setw(LABEL_WIDTH) << "Flyers per month:" << totalFlyers << endl;
    cout << setw(LABEL_WIDTH) << "Hours per month:" << totalHours << endl;
    cout << setw(LABEL_WIDTH) << "Monthly income ($):" << monthlyIncome << endl;
    cout << setw(LABEL_WIDTH) << "Quarterly income ($):" << monthlyIncome * 3 << endl;
    cout << setw(LABEL_WIDTH) << "Yearly income ($):" << monthlyIncome * 12 << endl;

    // Income per hour only makes sense when there were hours worked and money earned
    if (totalHours > 0.0 && monthlyIncome > 0.0)
    {
        cout << setw(LABEL_WIDTH) << "Income per hour ($):" << calculateIncomePerHour() << endl;
    }
    else
    {
        cout << setw(LABEL_WIDTH) << "Income per hour ($):" << "N/A" << endl;
    }

    cout << setw(LABEL_WIDTH) << "Sales status:" << getSalesStatus() << endl;
    cout << setw(LABEL_WIDTH) << "Monthly goal:" << getGoalStatus() << endl;
    cout << setw(LABEL_WIDTH) << "Designer level:" << levelToString(recommendLevel()) << endl;
    cout << "--------------------------------------------" << endl;
}

// Saves the same summary table to report.txt
void DesignSurvey::saveReport() const
{
    int totalFlyers = calculateTotalFlyers();
    double totalHours = calculateTotalHours();
    double monthlyIncome = calculateMonthlyIncome();
    ofstream outFile;

    outFile.open("report.txt");

    if (!outFile)
    {
        showError("Could not open report.txt.");
        return;
    }

    outFile << fixed << setprecision(2);
    outFile << "Graphic Design Summary" << endl;
    outFile << "--------------------------------------------" << endl;
    outFile << left << setw(LABEL_WIDTH) << "Flyer type:" << flyerType << endl;
    outFile << setw(LABEL_WIDTH) << "Favorite color:" << favoriteColor << endl;
    outFile << setw(LABEL_WIDTH) << "Price per flyer ($):" << pricePerFlyer << endl;
    outFile << endl;

    outFile << left << setw(12) << "Week" << right << setw(10) << "Flyers"
        << setw(10) << "Hours" << setw(14) << "Income ($)" << endl;
    for (int week = 0; week < WEEKS_IN_MONTH; week++)
    {
        outFile << "Week " << left << setw(7) << designWeeks[week].weekNumber
            << right << setw(10) << designWeeks[week].flyersCreated
            << setw(10) << designWeeks[week].hoursWorked
            << setw(14) << calculateIncome(designWeeks[week].flyersCreated) << endl;
    }
    outFile << endl;

    outFile << left << setw(LABEL_WIDTH) << "Flyers per month:" << totalFlyers << endl;
    outFile << setw(LABEL_WIDTH) << "Hours per month:" << totalHours << endl;
    outFile << setw(LABEL_WIDTH) << "Monthly income ($):" << monthlyIncome << endl;
    outFile << setw(LABEL_WIDTH) << "Quarterly income ($):" << monthlyIncome * 3 << endl;
    outFile << setw(LABEL_WIDTH) << "Yearly income ($):" << monthlyIncome * 12 << endl;

    if (totalHours > 0.0 && monthlyIncome > 0.0)
    {
        outFile << setw(LABEL_WIDTH) << "Income per hour ($):" << calculateIncomePerHour() << endl;
    }
    else
    {
        outFile << setw(LABEL_WIDTH) << "Income per hour ($):" << "N/A" << endl;
    }

    outFile << setw(LABEL_WIDTH) << "Sales status:" << getSalesStatus() << endl;
    outFile << setw(LABEL_WIDTH) << "Monthly goal:" << getGoalStatus() << endl;
    outFile << setw(LABEL_WIDTH) << "Designer level:" << levelToString(recommendLevel()) << endl;
    outFile << "--------------------------------------------" << endl;

    outFile.close();

    setConsoleColor(GOOD_COLOR);
    cout << "Saved this summary to report.txt." << endl;
    setConsoleColor(NORMAL_COLOR);
}
