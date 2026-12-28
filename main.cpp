#include <iostream>
#include "Labs/Labs.h"              // Labs.h is in the Labs subfolder
using namespace std;

int main()                          // the ONLY main() of the project
{
    int choice;
    do {
        cout << "\n===== CENG203 Data Structures Lab =====" << endl;
        cout << " 2. Labs/Lab#02.cpp - Project structure test" << endl;
        cout << " 3. Labs/Lab#03.cpp - Linked lists" << endl;
        cout << " 4. Labs/Lab#04.cpp - Stacks and queues" << endl;
        cout << " 5. Labs/Lab#05.cpp - Recursion" << endl;
        cout << " 6. Labs/Lab#06.cpp - Trees and BSTs" << endl;
        cout << " 7. Labs/Lab#07.cpp - Heaps and priority queues" << endl;
        cout << " 8. Labs/Lab#08.cpp - Hashing and hash tables" << endl;
        cout << " 9. Labs/Lab#09.cpp - Graphs" << endl;
        cout << "10. Labs/Lab#10.cpp - Graph algorithms" << endl;
		cout << "11. Labs/Lab#11.cpp - String processing and searching algorithms" << endl;
        cout << " 0. Exit" << endl;
        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {
        case 2:  runWeek02(); break;
        case 3:  runWeek03(); break;
        case 4:  runWeek04(); break;
        case 5:  runWeek05(); break;
        case 6:  runWeek06(); break;
        case 7:  runWeek07(); break;
        case 8:  runWeek08(); break;
        case 9:  runWeek09(); break;
        case 10: runWeek10(); break;
		case 11: runWeek11(); break;
        case 0:  cout << "Bye!" << endl; break;
        default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);

    return 0;
}
