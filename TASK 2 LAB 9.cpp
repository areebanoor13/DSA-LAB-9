#include <iostream>
#include <queue>
#include <stack>
#include <string>
using namespace std;

class TruckGarage {
private:
    queue<int> road;  
    stack<int> garage; 

public:
  
    void On_road(int truck_id) {
        road.push(truck_id);
        cout << "Truck " << truck_id << " is now on the road.\n";
    }

    void Enter_garage(int truck_id) {
        if (road.empty()) {
            cout << "No trucks on road to enter garage.\n";
            return;
        }

        if (road.front() == truck_id) {
            road.pop();
            garage.push(truck_id);
            cout << "Truck " << truck_id << " entered the garage.\n";
        } else {
            cout << "Truck " << truck_id << " is not at the road front. Cannot enter.\n";
        }
    }

    void Exit_garage(int truck_id) {
        if (garage.empty()) {
            cout << "Garage is empty!\n";
            return;
        }

        if (garage.top() == truck_id) {
            garage.pop();
            cout << "Truck " << truck_id << " exited the garage.\n";
        } else {
            cout << "Error: Truck " << truck_id << " is not near garage door!\n";
        }
    }

    void Show_trucks(string location) {
        if (location == "road") {
            if (road.empty()) {
                cout << "No trucks on the road.\n";
            } else {
                queue<int> temp = road;
                cout << "Trucks on road (front ? back): ";
                while (!temp.empty()) {
                    cout << temp.front() << " ";
                    temp.pop();
                }
                cout << endl;
            }
        }
        else if (location == "garage") {
            if (garage.empty()) {
                cout << "No trucks in garage.\n";
            } else {
                stack<int> temp = garage;
                cout << "Trucks in garage (top ? bottom): ";
                while (!temp.empty()) {
                    cout << temp.top() << " ";
                    temp.pop();
                }
                cout << endl;
            }
        }
        else {
            cout << "Invalid location. Use 'road' or 'garage'.\n";
        }
    }
};

int main() {
    TruckGarage tg;

    tg.On_road(101);
    tg.On_road(102);
    tg.On_road(103);

    tg.Show_trucks("road");

    tg.Enter_garage(101);
    tg.Enter_garage(102);
    tg.Show_trucks("garage");

    tg.Exit_garage(102); 
    tg.Exit_garage(101); 

    tg.Show_trucks("garage");
    tg.Show_trucks("road");

    return 0;
}
