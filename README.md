# CENG203 - Data Structures Lab

This repository holds the starter code, examples and solutions of the CENG203 Data Structures lab sessions. The whole semester uses **one** Visual Studio project, `CENG203_Lab`: every lab adds a folder for its topic and one test file to the same project – never a new project.

Use it to compare your own project's structure with the reference, to find a file that is missing from your project, or to review a lab afterwards.

- **Before a lab** the repository holds the starter code: complete headers, the given functions, and a stub marked `// TODO` for every function you write in Part B of the worksheet.
- **After the lab** the solutions replace the stubs.

Stuck with the project structure? Check [Repository layout](#repository-layout), then [Check that every file is in the project](#check-that-every-file-is-in-the-project), then [Troubleshooting](#troubleshooting).

## Repository layout

```text
CENG203_Lab/
├── CENG203_Lab.slnx               # solution: open this (a Visual Studio 2022 project has CENG203_Lab.sln)
├── CENG203_Lab.vcxproj            # project: the list of compiled files + the build settings
├── CENG203_Lab.vcxproj.filters    # Solution Explorer view only; does not decide what is compiled
├── .gitattributes
├── .gitignore                     # keeps the build output out of Git
├── LICENSE
├── README.md
├── main.cpp                       # the ONLY main(): the lab menu
├── Labs/
│   ├── Labs.h                     # one prototype per lab: void runWeekNN();
│   ├── Week02.cpp                 # test code of Lab #2: runWeek02()
│   ├── Week03.cpp ... Week10.cpp
│   └── Week11.cpp                 # test code of Lab #11: runWeek11()
├── LinkedList/                    # Labs #2 and #3 (recursive functions added in Lab #5)
│   ├── Node.h
│   ├── LinkedList.h, LinkedList.cpp
│   ├── CircularList.h, CircularList.cpp
│   ├── DNode.h
│   └── DoublyLinkedList.h, DoublyLinkedList.cpp
├── Stack/                         # Lab #4
│   ├── Stack.h, Stack.cpp
│   └── ArrayStack.h, ArrayStack.cpp
├── Queue/                         # Lab #4
│   ├── Queue.h, Queue.cpp
│   └── CircularQueue.h, CircularQueue.cpp
├── Recursion/                     # Lab #5
│   └── Recursion.h, Recursion.cpp
├── Tree/                          # Lab #6
│   ├── TreeNode.h
│   ├── TreeUtils.h, TreeUtils.cpp
│   ├── BST.h, BST.cpp
│   └── ExpressionTree.h, ExpressionTree.cpp
├── Heap/                          # Lab #7
│   ├── MaxHeap.h, MaxHeap.cpp
│   └── PriorityQueue.h, PriorityQueue.cpp
├── Hash/                          # Lab #8
│   ├── HashFunctions.h, HashFunctions.cpp
│   ├── HashTableChaining.h, HashTableChaining.cpp
│   └── HashTableOpen.h, HashTableOpen.cpp
├── Graph/                         # Labs #9 and #10
│   ├── Graph.h, Graph.cpp
│   └── WeightedGraph.h, WeightedGraph.cpp
└── Strings/                       # Lab #11
    └── StringOps.h, StringOps.cpp
```

**Build output.** Building creates `x64\`, `Debug\` (or `Release\`) and the hidden `.vs\` folder; in this repository Visual Studio also puts the object files into an inner `CENG203_Lab\` folder. These folders are generated, Git ignores them, and they never hold source files.

**Where your folders belong.** Every source folder sits next to `CENG203_Lab.vcxproj` and `main.cpp`. If your own `.vcxproj` is one level deeper (`CENG203_Lab\CENG203_Lab\CENG203_Lab.vcxproj`, because **Place solution and project in the same directory** was not ticked), that inner folder is your project folder, and the source folders belong there.

## Rules of the course project

1. **One solution, one project** for the whole semester. A new topic means a new folder – never a new project.
2. **Exactly one `main()`**, in `main.cpp`. It only shows the menu. The test code of each lab is a function `runWeekNN()` in `Labs\WeekNN.cpp`, declared in `Labs\Labs.h`.
3. **One topic = one folder. One class = one header + one source file** with the class's name: the class declaration goes into the `.h`, the function bodies into the `.cpp` (`Graph\Graph.h` and `Graph\Graph.cpp` → `class Graph`).
4. **Every header starts with `#pragma once`** and holds declarations only: no function bodies and no `using namespace std;`. Inside a header, write `std::vector<int>`, `std::list<int>`.
5. **Includes use relative paths:** in the same folder `#include "Node.h"`; from `Labs\WeekNN.cpp` `#include "../Graph/Graph.h"`; from `main.cpp` `#include "Labs/Labs.h"`. Library headers use angle brackets: `<vector>`, `<list>`, `<queue>`.
6. **Short path:** keep the project in a folder without spaces or Turkish characters, outside OneDrive-synced folders, for example `C:\CENG203\CENG203_Lab`.
7. **Open the solution file** (`CENG203_Lab.slnx` or `CENG203_Lab.sln`), not the folder.
8. **Never edit or commit** the generated build folders (`x64\`, `Debug\`, `Release\`, `.vs\`).

## Lab numbers and file names

The number `NN` in `Labs\WeekNN.cpp`, the menu option and the number of the Lab Worksheet are the same: Lab Worksheet #11 → `Labs\Week11.cpp` → `runWeek11()` → menu option **11**.

The course week of the lecture slides is a different number. Lab #9 (Graphs) belongs to course week 11, Lab #10 (Graph algorithms) to course week 12, and Lab #11 (String processing and searching algorithms) to course week 13; the upcoming Lab #12 belongs to course week 14.

## Get the repository

Keep your own `CENG203_Lab` project and repository. Put this repository **next to** your project as a reference copy – never inside your project folder.

### Clone with Git

In PowerShell:

```powershell
cd C:\CENG203
git clone https://github.com/rushout912/CENG203_Lab.git CENG203_Lab_Reference
```

The second name puts the copy into `C:\CENG203\CENG203_Lab_Reference`, so it does not collide with your own `C:\CENG203\CENG203_Lab`. To get the newest starter code and solutions later:

```powershell
cd C:\CENG203\CENG203_Lab_Reference
git pull
```

### Download a ZIP

On the repository page, select **Code > Download ZIP**. Right-click the ZIP file, choose **Extract All…**, then open the extracted folder `CENG203_Lab-master`.

### Copy a file into your own project

1. With File Explorer, copy the file into the **same folder** of your project, for example `Graph\Graph.h` into `C:\CENG203\CENG203_Lab\Graph\`. If your project already has the file, compare the two before you overwrite yours.
2. In Visual Studio, turn on **Show All Files** in Solution Explorer, right-click the greyed file and choose **Include In Project**.
3. Select **File > Save All** (**Ctrl+Shift+S**), then build.

Do not copy `CENG203_Lab.vcxproj`, `CENG203_Lab.vcxproj.filters` or the solution file over your own. They hold your project's settings, and this repository's project was saved by Visual Studio 2026.

## Open, build, and run

Install Visual Studio 2022 (as in the lab) or Visual Studio 2026 with the **Desktop development with C++** workload.

1. Double-click the solution file: `CENG203_Lab.slnx` in this repository, `CENG203_Lab.sln` in a project created with Visual Studio 2022. You can also use **File > Open > Project/Solution**.
2. Solution Explorer must show **Solution 'CENG203_Lab'** with the project **CENG203_Lab**, `main.cpp`, the `Labs` folder and the topic folders. If you see only folders and the toolbar says **Select Startup Item…**, you opened the folder instead of the solution – see [Troubleshooting](#troubleshooting).
3. Select **Build > Build Solution** (**Ctrl+Shift+B**). The Output window must end with `1 succeeded`.
4. Select **Debug > Start Without Debugging** (**Ctrl+F5**). In the menu, enter the lab number (2–11); 0 exits.

### Opening this repository with Visual Studio 2022

This repository was saved by Visual Studio 2026: the solution file has the newer `.slnx` format, and the project uses the platform toolset `v145`. Visual Studio 2022 uses `v143`.

- If Visual Studio 2022 does not open `CENG203_Lab.slnx`, open `CENG203_Lab.vcxproj` instead (**File > Open > Project/Solution**).
- If Visual Studio offers to retarget the project, accept it.
- If the build stops with `error MSB8020: The build tools for v145 (Platform Toolset = 'v145') cannot be found`, right-click the solution and choose **Retarget solution**. Or right-click the project > **Properties**, set **Configuration: All Configurations** and **Platform: All Platforms**, then set **Configuration Properties > General > Platform Toolset** to **Visual Studio 2022 (v143)**.

### Create the project (only if you do not have one)

1. Choose **Create a new project**, set the filters to **C++**, **Windows** and **Console**, and select **Empty Project**. (A **Console App** works too: rename its `CENG203_Lab.cpp` to `main.cpp` in Solution Explorer.)
2. Name the project `CENG203_Lab`, set the location to `C:\CENG203\` and tick **Place solution and project in the same directory**.
3. Turn on **Show All Files** in Solution Explorer. Create the folders and files of the [layout](#repository-layout) with **Add > New Folder** and **Add > New Item…**, or copy them from this repository and choose **Include In Project** for each.
4. Select **File > Save All**, then build and run.

## Add a new lab to your project

The example adds Lab #12. Use the folder, file and class names of your worksheet.

1. **Topic folder** (only for a new topic – Lab #10, for example, added its class to the existing `Graph` folder). Turn on **Show All Files** in Solution Explorer, right-click the project **CENG203_Lab** > **Add > New Folder**, and name the folder after the topic. With Show All Files off, the same menu offers **New Filter** instead: a filter exists only inside Visual Studio, not on disk.
2. **Class files.** Right-click the topic folder > **Add > New Item…** (**Ctrl+Shift+A**) > **Header File (.h)** > `ClassName.h`. Do it again with **C++ File (.cpp)** > `ClassName.cpp`. Check that **Location** ends with the folder's name.
3. **Test file.** Right-click the `Labs` folder > **Add > New Item…** > **C++ File (.cpp)** > `Week12.cpp`:

   ```cpp
   #include "Labs.h"
   #include "../Folder/ClassName.h"     // the headers this lab uses
   #include <iostream>
   using namespace std;

   void runWeek12()
   {
       cout << "--- Week 12 ---" << endl;
       // the test code of the worksheet
   }
   ```

4. **`Labs\Labs.h`.** At the end of the file, after `void runWeek11();`, add:

   ```cpp
   void runWeek12();
   ```

5. **`main.cpp`.** In the menu, after the line `cout << "11. Labs/Lab#11.cpp - String processing and operations" << endl;`, add:

   ```cpp
           cout << "12. Labs/Lab#12.cpp - Sorting and searching" << endl;
   ```

   In the `switch`, after the line `case 11: runWeek11(); break;`, add:

   ```cpp
           case 12: runWeek12(); break;
   ```

6. **Save the project.** Select **File > Save All** (**Ctrl+Shift+S**). This writes the new files into `CENG203_Lab.vcxproj`; without it they exist on disk but are never compiled.
7. **Build and run.** The Output window lists every `.cpp` it compiles – look for `Week12.cpp` and your new class file. Run with **Ctrl+F5** and choose **12**.
8. **Commit and push** at the end of the lab.

## Check that every file is in the project

Visual Studio compiles only the files listed in `CENG203_Lab.vcxproj`. A file that is on disk – even one you can see in Solution Explorer – but missing from that list is never compiled, and the linker reports `LNK2019` for everything in it.

**Check.** After a build, the Output window lists every `.cpp` that was compiled. Or list what the project knows, in PowerShell inside the project folder:

```powershell
cd C:\CENG203\CENG203_Lab
Select-String -Path CENG203_Lab.vcxproj -Pattern 'ClCompile Include|ClInclude Include'
```

Every `.cpp` needs one `<ClCompile Include="…" />` line and every `.h` one `<ClInclude Include="…" />` line. Paths are relative to the `.vcxproj` and use backslashes. Compare the result with the [layout](#repository-layout). For Lab #11 these lines are needed:

```xml
<ClCompile Include="Labs\Week11.cpp" />
<ClCompile Include="Strings\StringOps.cpp" />
<ClInclude Include="Strings\StringOps.h" />
```

**Repair.** In Solution Explorer, turn on **Show All Files**, right-click the greyed file, choose **Include In Project**, then **File > Save All**. Or by hand:

1. Close the solution (**File > Close Solution**), or right-click the project > **Unload Project**.
2. Open `CENG203_Lab.vcxproj` with Notepad. Add the missing lines inside the `<ItemGroup>` that holds the `<ClCompile …/>` lines (for a `.cpp`) or the `<ClInclude …/>` lines (for a `.h`). Keep the closing `/>`.
3. Save, then reopen the solution (or **Reload Project**) and build. If Visual Studio says the project file cannot be loaded, a quote or bracket is missing.

`CENG203_Lab.vcxproj.filters` only arranges Solution Explorer. A file that is listed there but not in the `.vcxproj` is not compiled. If the `.filters` file is damaged, delete it; Visual Studio recreates it on the next save.

## Troubleshooting

| What you see | Cause | Fix |
|---|---|---|
| `Unable to start program '…\CENG203_Lab.exe'. The system cannot find the file specified.` – or the dialog *There were build errors. Would you like to continue and run the last successful build?* | The build failed or never ran, so there is no new `.exe`. | Answer **No**. Open **View > Error List**, fix the **first** error, build until the Output window says `1 succeeded`, then run. |
| The toolbar shows **Select Startup Item…** instead of **Local Windows Debugger**. | The folder was opened, not the solution (Folder View). | In Solution Explorer, click **Switch Views** and choose the solution file, or open it with **File > Open > Project/Solution**. |
| `error LNK2019: unresolved external symbol …` | The `.cpp` is not in the project, or a body is missing or misspelled – for example `bool hasCycle() const` without `Graph::` in front. | [Check the project file](#check-that-every-file-is-in-the-project). Write `ClassName::` before every function name in the `.cpp`. |
| `error LNK2005: main already defined in main.obj` | A second file with its own `main()` is in the project. | Turn that `main()` into a normal function, call it from `runWeekNN()`, and remove the extra file from the project. |
| `error LNK2005: "…" already defined in ….obj`, or `error C2011: 'ClassName': 'class' type redefinition` | A function body is in a header that several `.cpp` files include, or the header has no `#pragma once`. | Function bodies go into the `.cpp`. The first line of every header is `#pragma once`. |
| `fatal error C1083: Cannot open include file: 'Graph.h'` | Wrong relative path. | From `Labs\WeekNN.cpp` write `"../Graph/Graph.h"`; from `main.cpp` write `"Labs/Labs.h"`. |
| `error C2511: … overloaded member function not found in 'Graph'` | The first line of the body in the `.cpp` differs from the declaration in the `.h` – often the `const` at the end is missing. | Copy the line from the header, put `ClassName::` before the name and keep the `const`. |
| `error C2662: … cannot convert 'this' pointer from 'const Graph' to 'Graph &'` | A `const` function calls a function that is not `const`. | Add `const` to the called function, in the `.h` and in the `.cpp`. |
| `error C2572: … redefinition of default argument: parameter 2` | A default value such as `= -1` was typed again in the `.cpp`. | Write a default value only once, in the declaration in the `.h`. |
| `error C2065: 'queue': undeclared identifier` or `error C2039: 'list': is not a member of 'std'` | A library header is missing, or a header uses a name without `std::`. | Add `#include <queue>`, `<list>` or `<vector>` to the file that uses the name; write `std::` inside headers. |
| `LNK1168: cannot open …\CENG203_Lab.exe for writing` | The program from the previous run is still open. | Close the console window and build again. |
| The program behaves like an old version. | The build failed and the old `.exe` was started. | Read the Output window, then **Build > Rebuild Solution**. |
| New folders or files appear inside `x64\`, `Debug\` or the inner `CENG203_Lab\` build folder. | They were created by right-clicking a build folder in Folder View. | Move them with File Explorer next to `CENG203_Lab.vcxproj` and `main.cpp`, then **Include In Project**. |
| `error MSB8020: The build tools for v145 (Platform Toolset = 'v145') cannot be found` | This repository was opened with Visual Studio 2022. | See [Opening this repository with Visual Studio 2022](#opening-this-repository-with-visual-studio-2022). |

## Lab sessions

| Lab | Date | Menu option and test file | Folders | Topics |
|---|---|---|---|---|
| #1 | 24.09.2026 | – (a separate console app) | – | C++ review: program structure, data types, input and output, decisions and loops, arrays, functions and classes; creating and running a console app in Visual Studio. |
| #2 | 01.10.2026 | 2 – `Labs/Week02.cpp` | `LinkedList/` | One project for the whole semester: solution vs. project, headers vs. source files, `#include` and include guards, class declarations, linker and multiple-definition errors, the build cycle. |
| #3 | 08.10.2026 | 3 – `Labs/Week03.cpp` | `LinkedList/` | Singly linked lists: insert, search, update, insert at an index, delete, merge; circular and doubly linked lists. |
| #4 | 15.10.2026 | 4 – `Labs/Week04.cpp` | `Stack/`, `Queue/` | Stacks (linked and array), string reversal, balanced brackets, undo/redo; queues (linked and circular array), a queue made of two stacks. |
| #5 | 22.10.2026 | 5 – `Labs/Week05.cpp` | `Recursion/`, `LinkedList/` | Recursion and stack tracing: infinite recursion and stack overflow, tail vs. non-tail recursion, factorial and power, indirect recursion, recursion on a linked list, tree recursion. |
| #6 | 05.11.2026 | 6 – `Labs/Week06.cpp` | `Tree/` | Trees and binary search trees: traversals, height, level order, insert, find, min/max, remove, expression trees. |
| #7 | 19.11.2026 | 7 – `Labs/Week07.cpp` | `Heap/` | Heaps and priority queues: the array as a tree, insert and bubble up, remove the maximum and bubble down, order analysis, a priority queue. |
| #8 | 03.12.2026 | 8 – `Labs/Week08.cpp` | `Hash/` | Hashing and hash tables: hash functions, separate chaining, linear and quadratic probing, double hashing, load factor, removal with tombstones. |
| #9 | 10.12.2026 | 9 – `Labs/Week09.cpp` | `Graph/` | Graphs and graph representations: adjacency lists and adjacency matrix, degrees, cycle detection with depth-first search, DAGs, topological sort (Kahn's method). |
| #10 | 17.12.2026 | 10 – `Labs/Week10.cpp` | `Graph/` | Graph algorithms: breadth-first search, shortest paths by number of edges, rebuilding a path from the parents, connected components, weighted graphs, Dijkstra's algorithm with a min-heap, negative weights, choosing a shortest-path algorithm. |
| #11 | 24.12.2026 | 11 – `Labs/Week11.cpp` | `Strings/` | String processing and searching algorithms: `std::string` operations, string equality vs. C-string pointer comparison, prefixes and suffixes, match length at a shift, naive (brute-force) pattern matching, longest prefix-suffix (LPS) table by definition and in one pass, Knuth–Morris–Pratt (KMP) search, and comparison counts. |

### Upcoming labs

| Lab | Course week | Menu option and test file | Topics |
|---|---|---|---|
| #12 | Week 14 | 12 – `Labs/Week12.cpp` | Sorting and searching algorithms (review and integration) |

The worksheet of each lab names the folders and files it adds.

## License

See [LICENSE](LICENSE) for the terms that apply to use and redistribution of this repository.
