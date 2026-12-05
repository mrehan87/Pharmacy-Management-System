
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>
#include <stdexcept>

#include <winsock2.h>
#include <ws2tcpip.h>

#include "include/Medicine.h"
#include "include/Inventory.h"

#pragma comment(lib, "ws2_32.lib")

using namespace std;

const string DATA_FILE = "data/medicines.txt";

// Decode URL-encoded form values
string urlDecode(const string& value) {
    string result;

    for (size_t i = 0; i < value.length(); i++) {
        if (value[i] == '+') {
            result += ' ';
        }
        else if (value[i] == '%' && i + 2 < value.length()) {
            try {
                result += static_cast<char>(
                    stoi(value.substr(i + 1, 2), nullptr, 16)
                );
                i += 2;
            }
            catch (...) {
                result += value[i];
            }
        }
        else {
            result += value[i];
        }
    }

    return result;
}

// Parse form data
map<string, string> parseForm(const string& body) {
    map<string, string> data;
    stringstream ss(body);
    string item;

    while (getline(ss, item, '&')) {
        size_t pos = item.find('=');

        if (pos != string::npos) {
            string key = urlDecode(item.substr(0, pos));
            string value = urlDecode(item.substr(pos + 1));
            data[key] = value;
        }
    }

    return data;
}

// Escape special JSON characters
string jsonEscape(const string& value) {
    string result;

    for (char c : value) {
        switch (c) {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default: result += c;
        }
    }

    return result;
}

// Convert medicine list to JSON
string medicinesToJson(const vector<Medicine>& medicines) {
    stringstream json;
    json << "[";

    for (size_t i = 0; i < medicines.size(); i++) {
        const Medicine& m = medicines[i];

        if (i > 0) {
            json << ",";
        }

        json << "{"
             << "\"id\":\"" << jsonEscape(m.getId()) << "\","
             << "\"name\":\"" << jsonEscape(m.getName()) << "\","
             << "\"category\":\"" << jsonEscape(m.getCategory()) << "\","
             << "\"qty\":" << m.getQuantity() << ","
             << "\"price\":" << m.getPrice() << ","
             << "\"minimum\":" << m.getMinimumStock() << ","
             << "\"expiry\":\"" << jsonEscape(m.getExpiryDate()) << "\","
             << "\"supplier\":\"" << jsonEscape(m.getSupplier()) << "\""
             << "}";
    }

    json << "]";
    return json.str();
}

// Send HTTP response
void sendResponse(SOCKET client, int status, const string& body) {
    string statusText = status == 200 ? "OK" :
                        status == 201 ? "Created" :
                        status == 400 ? "Bad Request" :
                        status == 404 ? "Not Found" :
                        status == 409 ? "Conflict" :
                        "Internal Server Error";

    string response =
        "HTTP/1.1 " + to_string(status) + " " + statusText + "\r\n"
        "Content-Type: application/json; charset=utf-8\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Connection: close\r\n"
        "Content-Length: " + to_string(body.size()) + "\r\n\r\n"
        + body;

    send(client, response.c_str(), static_cast<int>(response.size()), 0);
}

// Read complete HTTP request
string receiveRequest(SOCKET client) {
    string request;
    char buffer[4096];

    while (true) {
        int received = recv(client, buffer, sizeof(buffer), 0);

        if (received <= 0) {
            break;
        }

        request.append(buffer, received);

        size_t headerEnd = request.find("\r\n\r\n");

        if (headerEnd != string::npos) {
            size_t contentLength = 0;
            string headers = request.substr(0, headerEnd);
            stringstream headerStream(headers);
            string line;

            while (getline(headerStream, line)) {
                if (line.find("Content-Length:") != string::npos ||
                    line.find("content-length:") != string::npos) {
                    size_t colon = line.find(':');
                    contentLength = stoul(line.substr(colon + 1));
                }
            }

            size_t bodyStart = headerEnd + 4;

            if (request.size() >= bodyStart + contentLength) {
                break;
            }
        }

        if (request.size() > 1024 * 1024) {
            break;
        }
    }

    return request;
}

// Handle API requests
void handleRequest(SOCKET client, Inventory& inventory) {
    string request = receiveRequest(client);

    size_t firstLineEnd = request.find("\r\n");

    if (firstLineEnd == string::npos) {
        sendResponse(client, 400, "{\"error\":\"Invalid request\"}");
        return;
    }

    string firstLine = request.substr(0, firstLineEnd);
    stringstream lineStream(firstLine);

    string method, path, version;
    lineStream >> method >> path >> version;

    size_t bodyStart = request.find("\r\n\r\n");
    string body = bodyStart == string::npos
                    ? ""
                    : request.substr(bodyStart + 4);

    // Handle browser CORS preflight
    if (method == "OPTIONS") {
        sendResponse(client, 200, "{}");
        return;
    }

    // GET all medicines
    if (method == "GET" && path == "/api/medicines") {
        sendResponse(
            client,
            200,
            medicinesToJson(inventory.getAllMedicines())
        );
        return;
    }

    // Add medicine
    if (method == "POST" && path == "/api/medicines") {
        try {
            map<string, string> data = parseForm(body);

            Medicine medicine(
                data.at("id"),
                data.at("name"),
                data.at("category"),
                stoi(data.at("qty")),
                stod(data.at("price")),
                stoi(data.at("minimum")),
                data.at("expiry"),
                data.at("supplier")
            );

            if (medicine.getQuantity() < 0 ||
                medicine.getPrice() < 0 ||
                medicine.getMinimumStock() < 0) {
                throw invalid_argument("Invalid values");
            }

            if (inventory.searchMedicine(medicine.getId()) != nullptr) {
                sendResponse(client, 409,
                    "{\"error\":\"Medicine ID already exists\"}");
                return;
            }

            inventory.addMedicine(medicine);
            inventory.saveToFile(DATA_FILE);

            sendResponse(client, 201,
                "{\"message\":\"Medicine added successfully\"}");
        }
        catch (...) {
            sendResponse(client, 400,
                "{\"error\":\"Invalid or missing medicine details\"}");
        }

        return;
    }

    // Update medicine
    if (method == "PUT" &&
        path.find("/api/medicines/") == 0) {

        string id = urlDecode(path.substr(
            string("/api/medicines/").length()
        ));

        try {
            map<string, string> data = parseForm(body);

            bool updated = inventory.updateMedicine(
                id,
                data.at("name"),
                data.at("category"),
                stoi(data.at("qty")),
                stod(data.at("price")),
                stoi(data.at("minimum")),
                data.at("expiry"),
                data.at("supplier")
            );

            if (!updated) {
                sendResponse(client, 404,
                    "{\"error\":\"Medicine not found or invalid details\"}");
                return;
            }

            inventory.saveToFile(DATA_FILE);

            sendResponse(client, 200,
                "{\"message\":\"Medicine updated successfully\"}");
        }
        catch (...) {
            sendResponse(client, 400,
                "{\"error\":\"Invalid medicine details\"}");
        }

        return;
    }

    // Delete medicine
    if (method == "DELETE" &&
        path.find("/api/medicines/") == 0) {

        string id = urlDecode(path.substr(
            string("/api/medicines/").length()
        ));

        if (inventory.removeMedicine(id)) {
            inventory.saveToFile(DATA_FILE);
            sendResponse(client, 200,
                "{\"message\":\"Medicine deleted successfully\"}");
        }
        else {
            sendResponse(client, 404,
                "{\"error\":\"Medicine not found\"}");
        }

        return;
    }

    sendResponse(client, 404, "{\"error\":\"API endpoint not found\"}");
}

int main() {
    // Start Winsock
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "Winsock startup failed!\n";
        return 1;
    }

    // Create server socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (serverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed!\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Port 8080 could not be opened. Is another server running?\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        cout << "Server listen failed!\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    Inventory inventory;
    inventory.loadFromFile(DATA_FILE);

    cout << "\n====================================\n";
    cout << "   MEDSTOCK BACKEND API SERVER\n";
    cout << "====================================\n";
    cout << "Server running at http://localhost:8080\n";
    cout << "Medicine API: http://localhost:8080/api/medicines\n";
    cout << "Keep this terminal open while using the website.\n";
    cout << "Press Ctrl+C to stop the server.\n\n";

    while (true) {
        SOCKET client = accept(serverSocket, nullptr, nullptr);

        if (client == INVALID_SOCKET) {
            continue;
        }

        handleRequest(client, inventory);
        closesocket(client);
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}





// #include <iostream>
// #include <string>
// #include <limits>
// #include "include/Medicine.h"
// #include "include/Inventory.h"

// using namespace std;

// int main() {

//     Inventory inventory;
//     const string filename = "data/medicines.txt";

//     // Load existing records
//     inventory.loadFromFile(filename);

//     int choice;

//     cout << "\n====================================\n";
//     cout << "  MEDSTOCK PHARMACY MANAGEMENT SYSTEM\n";
//     cout << "====================================\n";

//     do {
//         cout << "\n========== MAIN MENU ==========\n";
//         cout << "1. Add Medicine\n";
//         cout << "2. Search Medicine by ID\n";
//         cout << "3. Remove Medicine\n";
//         cout << "4. Exit\n";
//         cout << "Enter your choice: ";

//         if (!(cin >> choice)) {
//             cin.clear();
//             cin.ignore(numeric_limits<streamsize>::max(), '\n');
//             cout << "Invalid input!\n";
//             continue;
//         }

//         if (choice == 1) {

//             string id, name, category, expiryDate, supplier;
//             int quantity, minimumStock;
//             double price;

//             cout << "\nEnter Medicine ID: ";
//             cin >> ws;
//             getline(cin, id);

//             cout << "Enter Medicine Name: ";
//             getline(cin, name);

//             cout << "Enter Category: ";
//             getline(cin, category);

//             cout << "Enter Quantity: ";
//             cin >> quantity;

//             cout << "Enter Price: ";
//             cin >> price;

//             cout << "Enter Minimum Stock: ";
//             cin >> minimumStock;

//             cout << "Enter Expiry Date (YYYY-MM-DD): ";
//             cin >> ws;
//             getline(cin, expiryDate);

//             cout << "Enter Supplier Name: ";
//             getline(cin, supplier);

//             if (quantity < 0 || price < 0 || minimumStock < 0) {
//                 cout << "Invalid quantity, price or minimum stock!\n";
//                 continue;
//             }

//             Medicine medicine(
//                 id, name, category, quantity, price,
//                 minimumStock, expiryDate, supplier
//             );

//             inventory.addMedicine(medicine);
//             inventory.saveToFile(filename);
//         }

//         else if (choice == 2) {

//             string id;

//             cout << "\nEnter Medicine ID: ";
//             cin >> ws;
//             getline(cin, id);

//             Medicine* medicine = inventory.searchMedicine(id);

//             if (medicine != nullptr) {
//                 cout << "\nMedicine Found:\n";
//                 medicine->display();
//             }
//             else {
//                 cout << "\nMedicine not found!\n";
//             }
//         }

//         else if (choice == 3) {

//             string id;

//             cout << "\nEnter Medicine ID to remove: ";
//             cin >> ws;
//             getline(cin, id);

//             if (inventory.removeMedicine(id)) {
//                 inventory.saveToFile(filename);
//                 cout << "Medicine removed successfully!\n";
//             }
//             else {
//                 cout << "Medicine not found!\n";
//             }
//         }

//         else if (choice == 4) {
//             inventory.saveToFile(filename);
//             cout << "\nThank you for using MedStock!\n";
//         }

//         else {
//             cout << "Invalid choice! Try again.\n";
//         }

//     } while (choice != 4);

//     return 0;
// }
