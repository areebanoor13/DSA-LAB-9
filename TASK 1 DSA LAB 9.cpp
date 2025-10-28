#include <iostream>
#include <string>
using namespace std;

struct Applicant {
    int id;
    float height;
    float weight;
    float eyesight;
    string testStatus;
    Applicant* next;
    Applicant* prev;
};

class ApplicantQueue {
private:
    Applicant* front;
    Applicant* rear;

public:
    ApplicantQueue() {
        front = rear = nullptr;
    }

    void enqueue(int id, float height, float weight, float eyesight, string status) {
        Applicant* newApplicant = new Applicant{id, height, weight, eyesight, status, nullptr, nullptr};
        if (!rear) {
            front = rear = newApplicant;
        } else {
            rear->next = newApplicant;
            newApplicant->prev = rear;
            rear = newApplicant;
        }
        cout << "Applicant " << id << " added to the queue.\n";
    }

    void dequeue() {
        if (!front) {
            cout << "Queue is empty!\n";
            return;
        }
        Applicant* temp = front;
        front = front->next;
        if (front)
            front->prev = nullptr;
        else
            rear = nullptr;

        cout << "Applicant " << temp->id << " has given the test and left the line.\n";
        delete temp;
    }

    void removeSecondApplicant() {
        if (!front || !front->next) {
            cout << "No second applicant exists!\n";
            return;
        }
        Applicant* second = front->next;
        cout << "Applicant " << second->id << " left the line due to urgency.\n";
        front->next = second->next;
        if (second->next)
            second->next->prev = front;
        else
            rear = front;
        delete second;
    }

    void displayQueue() {
        if (!front) {
            cout << "Queue is empty!\n";
            return;
        }
        cout << "\nCurrent Queue:\n";
        Applicant* temp = front;
        while (temp) {
            cout << "ID: " << temp->id
                 << " | Height: " << temp->height
                 << " | Weight: " << temp->weight
                 << " | Eyesight: " << temp->eyesight
                 << " | Status: " << temp->testStatus << endl;
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    ApplicantQueue q;

    for (int i = 1; i <= 7; i++)
        q.enqueue(i, 5.5 + i * 0.1, 60 + i * 2, 6.0 + i * 0.1, "Waiting");

    cout << endl;
    q.displayQueue();

    q.removeSecondApplicant();
    q.displayQueue();

    q.dequeue();
    q.displayQueue();

    return 0;
}
