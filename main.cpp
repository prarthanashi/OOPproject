/**
 * ============================================================================
 * Project Title : Roommate Peace Treaty - Household OOP Manager
 * Course        : Object-Oriented Programming (OOP)
 * Language      : C++17
 *
 * Mid-Semester OOP Concepts Preserved:
 *  1. Encapsulation: Private data members with public getters/setters.
 *  2. Constructors: Default and parameterized constructors across all classes.
 *  3. Operator Overloading: Overloaded binary '+' operator in Expense.
 *  4. Modularity: Separated headers (.h) and implementations (.cpp).
 *
 * Post-Mid-Semester OOP Concepts Integrated:
 *  1. Public, Private & Protected Inheritance (TreatyRecord, ValidatedInputHelper, RecordManagerBase).
 *  2. Runtime & Compile-Time Polymorphism (virtual displayRecord/getSummaryLine, operator+, operator<<, templates).
 *  3. Virtual Functions & Function Overriding (override in Roommate, Chore, Expense).
 *  4. Function Templates (getValidatedRange, readRawNumericInput, displayManagedRecords, selectRecordInteractive).
 *  5. Class Template (RecordManager<T> across all modules).
 *  6. Input/Output Streams, State Handling (fail, clear, good, eof), & Manipulators (setw, setprecision, fixed, setfill).
 *  7. Exception Handling (try, throw, catch), Re-throwing (throw;), and noexcept.
 *  8. STL Containers (std::vector), Iterators (cbegin/cend), & Algorithms (std::for_each, std::count_if, std::accumulate).
 * ============================================================================
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <numeric>
#include <algorithm>
#include <fstream>

#include "TreatyExceptions.h"
#include "TreatyRecord.h"
#include "RecordManager.h"
#include "InputHelpers.h"
#include "Roommate.h"
#include "Chore.h"
#include "Expense.h"

// ============================================================================
// UI Formatting Helpers (Stream Manipulators: setw, setfill)
// ============================================================================

void printDivider(char ch = '=', int length = 68) {
    std::cout << std::setfill(ch) << std::setw(length) << "" << std::setfill(' ') << "\n";
}

void printHeader(const std::string& title) {
    printDivider('=');
    std::cout << "   " << title << "\n";
    printDivider('=');
}

// Helper demonstrating explicit try, throw, catch, and re-throw (throw;) for Expense validation
Expense createValidatedExpense(const std::string& description, double amount, const std::string& payer) {
    try {
        if (amount <= 0.0) {
            throw InvalidExpenseException("Expense amount must be greater than $0.00.");
        }
        return Expense(description, amount, payer);
    } catch (const InvalidExpenseException&) {
        std::cout << "  >> [Expense Validation] Invalid amount rejected; re-throwing to module...\n";
        throw;
    }
}

// ============================================================================
// Module 1: Roommates Management
// ============================================================================

void viewAllRoommates(const RecordManager<Roommate>& roommates) {
    std::cout << "\n--- CURRENT REGISTERED ROOMMATES (" << roommates.count()
              << " | Revisions: " << roommates.getTotalChanges() << ") ---\n";
    if (roommates.isEmpty()) {
        std::cout << "  No roommates registered yet.\n";
        return;
    }
    // Function template using runtime polymorphism (const TreatyRecord&) & STL iterators
    displayManagedRecords(roommates);
}

void manageRoommatesMenu(RecordManager<Roommate>& roommates) {
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "       MODULE 1: ROOMMATES DIRECTORY     \n";
        std::cout << "========================================\n";
        std::cout << "1. View All Roommates\n";
        std::cout << "2. Add a New Roommate (Parameterized Constructor)\n";
        std::cout << "3. Add a Default Roommate (Default Constructor Demo)\n";
        std::cout << "4. Return to Main Menu\n";
        std::cout << "----------------------------------------\n";

        int choice = getValidInt(1, 4);

        if (choice == 1) {
            viewAllRoommates(roommates);
        } else if (choice == 2) {
            std::cout << "\n--- Add New Roommate ---\n";
            std::string name = getValidString("Enter roommate name: ");
            std::string contact = getValidString("Enter phone or email: ");
            std::string room = getValidString("Enter bedroom/room ID: ");

            // Instantiating using Parameterized Constructor
            Roommate newRoommate(name, contact, room);
            roommates.addRecord(newRoommate);
            const TreatyRecord& polyRef = newRoommate;  // Runtime polymorphism via base reference
            std::cout << ">> Success: Roommate \"" << polyRef.getSummaryLine()
                      << "\" added to the treaty records!\n";
        } else if (choice == 3) {
            // Demonstrating Default Constructor, Setters, and Output Stream operator<<
            std::cout << "\n--- Adding Roommate via Default Constructor ---\n";
            Roommate blankRoommate; // Invokes Roommate()
            std::cout << "Created default instance with initial values:\n";
            std::cout << blankRoommate; // Overloaded stream insertion operator<<

            std::cout << "Now populating values using public Setters (Encapsulation)...\n";
            std::string name = getValidString("Enter roommate name: ");
            std::string contact = getValidString("Enter phone or email: ");
            std::string room = getValidString("Enter bedroom/room ID: ");

            blankRoommate.setName(name);
            blankRoommate.setContact(contact);
            blankRoommate.setRoomNumber(room);

            roommates.addRecord(blankRoommate);
            std::cout << ">> Success: Roommate \"" << name << "\" configured and saved!\n";
        } else {
            break;
        }
    }
}

// ============================================================================
// Module 2: Household Chores Tracker
// ============================================================================

void viewAllChores(const RecordManager<Chore>& chores) {
    // STL Algorithm: std::count_if via RecordManager::countMatching
    size_t completedCount = chores.countMatching([](const Chore& c) {
        return c.getStatus();
    });
    size_t pendingCount = chores.count() - completedCount;

    std::cout << "\n--- HOUSEHOLD CHORES STATUS BOARD (" << chores.count()
              << " | Completed: " << completedCount
              << " | Pending: " << pendingCount << ") ---\n";
    if (chores.isEmpty()) {
        std::cout << "  No chores recorded yet. The apartment is spotless!\n";
        return;
    }
    displayManagedRecords(chores);
}

void manageChoresMenu(RecordManager<Chore>& chores, const RecordManager<Roommate>& roommates) {
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "       MODULE 2: HOUSEHOLD CHORES BOARD  \n";
        std::cout << "========================================\n";
        std::cout << "1. View All Chores\n";
        std::cout << "2. Add a New Chore\n";
        std::cout << "3. Mark a Chore as Completed\n";
        std::cout << "4. Return to Main Menu\n";
        std::cout << "----------------------------------------\n";

        int choice = getValidInt(1, 4);

        if (choice == 1) {
            viewAllChores(chores);
        } else if (choice == 2) {
            std::cout << "\n--- Add New Household Chore ---\n";
            std::string desc = getValidString("Enter chore description (e.g., Wash dishes): ");

            std::string assignee = "Unassigned";
            if (!roommates.isEmpty()) {
                std::cout << "\nAssign this task to:\n";
                std::cout << "0. Leave Unassigned\n";
                for (size_t i = 0; i < roommates.count(); ++i) {
                    std::cout << (i + 1) << ". " << roommates.getRecord(i).getName() << "\n";
                }
                int assignChoice = getValidInt(0, static_cast<int>(roommates.count()));
                if (assignChoice > 0) {
                    assignee = roommates.getRecord(static_cast<size_t>(assignChoice - 1)).getName();
                }
            } else {
                assignee = getValidString("Enter person responsible (or 'Unassigned'): ");
            }

            // Invokes Parameterized Constructor
            Chore newChore(desc, assignee, false);
            chores.addRecord(newChore);
            const TreatyRecord& polyRef = newChore;
            std::cout << ">> Success: Chore recorded (" << polyRef.getSummaryLine() << ")!\n";
        } else if (choice == 3) {
            if (chores.isEmpty()) {
                std::cout << ">> No chores available to update.\n";
                continue;
            }
            viewAllChores(chores);
            int choreIdx = 0;
            std::string prompt = "Select chore index to mark as COMPLETED (1 to "
                               + std::to_string(chores.count()) + "): ";
            // Demonstrates explicit try/throw/catch + throw; via selectRecordInteractive
            Chore& selectedChore = selectRecordInteractive(chores, prompt, choreIdx);
            selectedChore.markAsCompleted();  // noexcept
            chores.notifyRecordUpdated();
            std::cout << ">> Great job! Chore #" << choreIdx << " is now marked as [COMPLETED]!\n";
        } else {
            break;
        }
    }
}

// ============================================================================
// Module 3: Shared Expenses Ledger
// ============================================================================

void viewAllExpenses(const RecordManager<Expense>& expenses) {
    std::cout << "\n--- SHARED EXPENSES LEDGER (" << expenses.count() << ") ---\n";
    if (expenses.isEmpty()) {
        std::cout << "  No expenses logged yet.\n";
        return;
    }
    displayManagedRecords(expenses);

    // STL Algorithm (std::accumulate) over const_iterators (cbegin .. cend)
    double grandTotal = std::accumulate(
        expenses.cbegin(), expenses.cend(), 0.0,
        [](double runningSum, const Expense& exp) {
            return runningSum + exp.getAmount();
        }
    );

    std::cout << ">>> TOTAL HOUSEHOLD EXPENDITURE: $"
              << std::fixed << std::setprecision(2) << grandTotal << "\n";
}

void manageExpensesMenu(RecordManager<Expense>& expenses, const RecordManager<Roommate>& roommates) {
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "       MODULE 3: SHARED EXPENSES LEDGER  \n";
        std::cout << "========================================\n";
        std::cout << "1. View All Recorded Expenses\n";
        std::cout << "2. Record a New Expense\n";
        std::cout << "3. Return to Main Menu\n";
        std::cout << "----------------------------------------\n";

        int choice = getValidInt(1, 3);

        if (choice == 1) {
            viewAllExpenses(expenses);
        } else if (choice == 2) {
            std::cout << "\n--- Record New Shared Expense ---\n";
            std::string desc = getValidString("Enter expense description (e.g., Internet bill): ");

            // Explicit try/catch receiving re-thrown InvalidExpenseException from createValidatedExpense
            Expense newExpense;
            while (true) {
                try {
                    double amt = readRawNumericInput<double>("Enter amount ($): ");
                    newExpense = createValidatedExpense(desc, amt, "Shared");
                    break;
                } catch (const InvalidExpenseException& ex) {
                    std::cout << "  >> [Error] " << ex.what() << "\n";
                }
            }

            std::string payer = "Shared";
            if (!roommates.isEmpty()) {
                std::cout << "\nWho paid for this?\n";
                std::cout << "0. Shared / Split Equally\n";
                for (size_t i = 0; i < roommates.count(); ++i) {
                    std::cout << (i + 1) << ". " << roommates.getRecord(i).getName() << "\n";
                }
                int payerChoice = getValidInt(0, static_cast<int>(roommates.count()));
                if (payerChoice > 0) {
                    payer = roommates.getRecord(static_cast<size_t>(payerChoice - 1)).getName();
                }
            } else {
                payer = getValidString("Enter who paid (e.g., Alice, Bob): ");
            }

            newExpense.setPaidBy(payer);
            expenses.addRecord(newExpense);
            std::cout << ">> Success: Expense of $" << std::fixed << std::setprecision(2)
                      << newExpense.getAmount() << " recorded!\n";
        } else {
            break;
        }
    }
}

// ============================================================================
// Module 4: Operator Overloading Demonstration (Expense + Expense)
// ============================================================================

void demonstrateOperatorOverloading(RecordManager<Expense>& expenses) {
    printHeader("MODULE 4: OPERATOR OVERLOADING (Expense + Expense)");
    std::cout << "In C++, operator overloading provides a clean syntax to define custom\n"
              << "behaviors for standard operators when applied to user-defined objects.\n\n"
              << "Here, we overload the binary '+' operator on the Expense class:\n"
              << "    Expense combinedExpense = expenseA + expenseB;\n"
              << "This computes: combinedAmount = amtA + amtB, and combines the descriptions!\n\n";

    auto readExpenseEntry = [](int labelIndex) -> Expense {
        std::string desc = getValidString("Enter description for Expense #" + std::to_string(labelIndex) + ": ");
        Expense exp;
        while (true) {
            try {
                double amt = readRawNumericInput<double>("Enter amount for Expense #" + std::to_string(labelIndex) + ": $");
                exp = createValidatedExpense(desc, amt, "Shared");
                break;
            } catch (const InvalidExpenseException& ex) {
                std::cout << "  >> [Error] " << ex.what() << "\n";
            }
        }
        std::string payer = getValidString("Enter payer for Expense #" + std::to_string(labelIndex) + ": ");
        exp.setPaidBy(payer);
        return exp;
    };

    if (expenses.count() < 2) {
        std::cout << "[Note] You currently have " << expenses.count()
                  << " expense(s) logged. We need at least 2 expenses.\n";
        std::cout << "Would you like to enter two custom expenses to test right now? (1 = Yes, 2 = Back): ";
        int opt = getValidInt(1, 2);
        if (opt == 2) return;

        Expense exp1 = readExpenseEntry(1);
        Expense exp2 = readExpenseEntry(2);

        std::cout << "\n--- EXECUTING OVERLOADED '+' OPERATOR ---\n";
        Expense result = exp1 + exp2; // Compile-time polymorphism: operator+

        std::cout << "\n[Operand 1]\n" << exp1;
        std::cout << "\n[Operand 2]\n" << exp2;
        std::cout << "\n[Resulting Combined Object: (exp1 + exp2)]\n" << result;

        std::cout << "\nSave this combined result into the active ledger? (1 = Yes, 2 = No): ";
        if (getValidInt(1, 2) == 1) {
            expenses.addRecord(result);
            std::cout << ">> Saved to ledger!\n";
        }
        return;
    }

    // If we have at least 2 expenses in the ledger:
    viewAllExpenses(expenses);

    int idx1 = 0;
    int idx2 = 0;
    std::string prompt1 = "\nSelect the index of the FIRST expense to add (1 to " + std::to_string(expenses.count()) + "): ";
    const Expense& expA = selectConstRecordInteractive(expenses, prompt1, idx1);

    std::string prompt2 = "Select the index of the SECOND expense to add (1 to " + std::to_string(expenses.count()) + "): ";
    const Expense& expB = selectConstRecordInteractive(expenses, prompt2, idx2);

    printDivider('-', 55);
    std::cout << ">>> EXECUTING C++ CODE: Expense combined = expenses["
              << idx1 << "] + expenses[" << idx2 << "];\n";
    printDivider('-', 55);

    // Compile-time Polymorphism: Operator Overloading '+'
    Expense combined = expA + expB;

    std::cout << "\n[Left Operand / Expense #" << idx1 << "]:\n";
    expA.displayExpenseDetails();

    std::cout << "\n[Right Operand / Expense #" << idx2 << "]:\n";
    expB.displayExpenseDetails();

    std::cout << "\n[Combined Output / Resulting Expense Object]:\n";
    const TreatyRecord& combinedPoly = combined;  // Runtime polymorphism via base reference
    combinedPoly.displayRecord(std::cout);
    std::cout << "  Summary     : " << combinedPoly.getSummaryLine() << "\n";
    printDivider('-', 55);

    std::cout << "\nWould you like to save this combined expense into the ledger? (1 = Yes, 2 = No): ";
    if (getValidInt(1, 2) == 1) {
        expenses.addRecord(combined);
        std::cout << ">> Success: Combined expense added to shared records as Expense #"
                  << expenses.count() << "!\n";
    }
}

// ============================================================================
// Sample Data Seeder (Ensures app is immediately testable out-of-the-box)
// ============================================================================

void seedInitialData(RecordManager<Roommate>& roommates,
                     RecordManager<Chore>& chores,
                     RecordManager<Expense>& expenses) {
    // Initial Roommates
    roommates.emplaceRecord("Prarthana", "prarthana@abc.com", "Room A");
    roommates.emplaceRecord("Jayasree", "555-0142", "Room B");
    roommates.emplaceRecord("Nikhitha", "nik@peace.org", "Room C");

    // Initial Household Chores
    chores.emplaceRecord("Vacuum Living Room Rug", "Prarthana", false);
    chores.emplaceRecord("Empty Kitchen Trash & Recycling", "Jayasree", true);
    chores.emplaceRecord("Clean Bathroom & Restock Towels", "Nikhitha", false);

    // Initial Shared Expenses
    expenses.emplaceRecord("High-Speed Fiber Internet", 60.00, "Prarthana");
    expenses.emplaceRecord("Apartment Groceries & Snacks", 125.50, "Jayasree");
    expenses.emplaceRecord("Dishwashing Soap & Paper Towels", 18.75, "Nikhitha");
}

// ============================================================================
// Main Menu: Save and OOP Demonstration Helpers
// ============================================================================

void saveRecordsToFile(const RecordManager<Roommate>& roommates,
                       const RecordManager<Chore>& chores,
                       const RecordManager<Expense>& expenses) {
    std::ofstream output("treaty_records.txt");
    if (!output) {
        std::cout << "\n>> [Save Error] Could not create treaty_records.txt.\n";
        return;
    }

    output << "ROOMMATE PEACE TREATY - SAVED RECORDS\n\n";

    output << "ROOMMATES (" << roommates.count() << ")\n";
    for (size_t i = 0; i < roommates.count(); ++i) {
        const Roommate& roommate = roommates.getRecord(i);
        output << i + 1 << ". " << roommate.getName() << " | "
               << roommate.getContact() << " | " << roommate.getRoomNumber() << "\n";
    }

    output << "\nCHORES (" << chores.count() << ")\n";
    for (size_t i = 0; i < chores.count(); ++i) {
        const Chore& chore = chores.getRecord(i);
        output << i + 1 << ". " << chore.getDescription() << " | "
               << (chore.getStatus() ? "COMPLETED" : "PENDING") << " | "
               << chore.getAssignedRoommate() << "\n";
    }

    output << "\nEXPENSES (" << expenses.count() << ")\n";
    for (size_t i = 0; i < expenses.count(); ++i) {
        const Expense& expense = expenses.getRecord(i);
        output << i + 1 << ". " << expense.getDescription() << " | $"
               << std::fixed << std::setprecision(2) << expense.getAmount() << " | "
               << expense.getPaidBy() << "\n";
    }

    std::cout << "\n>> Records saved successfully to treaty_records.txt.\n";
}

void demonstrateOOPConcepts(const RecordManager<Roommate>& roommates,
                            const RecordManager<Chore>& chores,
                            const RecordManager<Expense>& expenses) {
    printHeader("OOP CONCEPT DEMONSTRATIONS");

    std::cout << "1. Inheritance\n"
              << "   Roommate, Chore, and Expense inherit publicly from TreatyRecord.\n\n";

    std::cout << "2. Runtime Polymorphism\n";
    if (!roommates.isEmpty()) {
        const TreatyRecord& record = roommates.getRecord(0);
        std::cout << "   Base-class reference calls Roommate override:\n"
                  << "   " << record.getSummaryLine() << "\n";
    }
    if (!chores.isEmpty()) {
        const TreatyRecord& record = chores.getRecord(0);
        std::cout << "   Base-class reference calls Chore override:\n"
                  << "   " << record.getSummaryLine() << "\n";
    }
    if (!expenses.isEmpty()) {
        const TreatyRecord& record = expenses.getRecord(0);
        std::cout << "   Base-class reference calls Expense override:\n"
                  << "   " << record.getSummaryLine() << "\n";
    }

    std::cout << "\n3. Compile-Time Polymorphism\n"
              << "   Use option 4 to combine two Expense objects with the overloaded '+' operator.\n"
              << "   Overloaded operator<< also supports printing record objects.\n\n";

    std::cout << "4. Class Templates\n"
              << "   RecordManager<T> is instantiated as RecordManager<Roommate>,\n"
              << "   RecordManager<Chore>, and RecordManager<Expense>.\n";
}

// ============================================================================
// Main Application Entry Point
// ============================================================================

int main() {
    // Class Template instances managing each domain entity
    RecordManager<Roommate> roommates;
    RecordManager<Chore> chores;
    RecordManager<Expense> expenses;

    try {
        seedInitialData(roommates, chores, expenses);

        int choice = -1;
        while (choice != 0) {
            std::cout << "\n";
            printDivider('=');
            std::cout << "          ROOMMATE PEACE TREATY : HOUSEHOLD OOP MANAGER\n";
            std::cout << "      (C++ Object-Oriented Programming College Assignment)\n";
            printDivider('=');
            std::cout << " 1. Manage roommates\n";
            std::cout << " 2. Manage chores\n";
            std::cout << " 3. Manage expenses\n";
            std::cout << " 4. Combine two expenses (+)\n";
            std::cout << " 5. OOP concept demonstrations\n";
            std::cout << " 6. Save records now\n";
            std::cout << " 0. Save and exit\n";
            printDivider('-');

            choice = getValidInt(0, 6);

            switch (choice) {
                case 1:
                    manageRoommatesMenu(roommates);
                    break;
                case 2:
                    manageChoresMenu(chores, roommates);
                    break;
                case 3:
                    manageExpensesMenu(expenses, roommates);
                    break;
                case 4:
                    demonstrateOperatorOverloading(expenses);
                    break;
                case 5:
                    demonstrateOOPConcepts(roommates, chores, expenses);
                    break;
                case 6:
                    saveRecordsToFile(roommates, chores, expenses);
                    break;
                case 0:
                    saveRecordsToFile(roommates, chores, expenses);
                    std::cout << "\n";
                    printDivider('*');
                    std::cout << "  Thank you for using Roommate Peace Treaty!\n";
                    std::cout << "  \"Peace at home begins with clear OOP contracts!\"\n";
                    printDivider('*');
                    break;
                default:
                    break;
            }
        }
    } catch (const TreatyException& ex) {
        std::cout << "\n>> [Terminated] " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
