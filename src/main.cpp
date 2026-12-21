#include <iostream>
#include <string>
#include <vector>

using namespace std;

// 1. 巴士班次类 (OOP 封装)
class BusTrip {
private:
    string tripID;
    string route;
    string departureTime;
    int maxSeats;
    int bookedSeats;

public:
    BusTrip(string id, string r, string time, int seats)
        : tripID(id), route(r), departureTime(time), maxSeats(seats), bookedSeats(0) {}

    string getTripID() const { return tripID; }
    int getAvailableSeats() const { return maxSeats - bookedSeats; }

    void displayInfo() const {
        cout << "[" << tripID << "] " << route
             << " | 发车时间: " << departureTime
             << " | 剩余座位: " << getAvailableSeats() << "/" << maxSeats << endl;
    }

    bool bookSeat() {
        if (bookedSeats < maxSeats) {
            bookedSeats++;
            return true;
        }
        return false;
    }
};

// 2. 主程序 (终端菜单)
int main() {
    // 模拟 UTHM 校园巴士路线数据
    vector<BusTrip> trips = {
        BusTrip("B01", "Kolej Kediaman Perwira -> FKEE / Main Campus", "08:00 AM", 30),
        BusTrip("B02", "Kolej Kediaman Tun Fatimah -> Library", "08:15 AM", 30),
        BusTrip("B03", "Main Campus -> Kolej Kediaman Perwira", "05:00 PM", 2) // 设为2个座位方便测试满座
    };

    int choice;
    string studentID;

    do {
        cout << "\n=== UTHM Campus Bus Booking System ===" << endl;
        cout << "1. 查看所有巴士班次" << endl;
        cout << "2. 预订座位 (Book Seat)" << endl;
        cout << "0. 退出系统" << endl;
        cout << "请选择操作: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\n--- 今日巴士时刻表 ---" << endl;
            for (const auto& trip : trips) {
                trip.displayInfo();
            }
        } else if (choice == 2) {
            cout << "请输入你的 Student ID (例如: AE240001): ";
            cin >> studentID;
            cout << "请输入要预订的班次编号 (例如: B01): ";
            string id;
            cin >> id;

            bool found = false;
            for (auto& trip : trips) {
                if (trip.getTripID() == id) {
                    found = true;
                    if (trip.bookSeat()) {
                        cout << "预订成功！学生 " << studentID << " 已成功预订班次 " << id << "。" << endl;
                    } else {
                        cout << "预订失败！该班次座位已满。" << endl;
                    }
                    break;
                }
            }
            if (!found) {
                cout << "未找到该班次编号，请重试。" << endl;
            }
        } else if (choice != 0) {
            cout << "无效输入，请重新选择。" << endl;
        }

    } while (choice != 0);

    cout << "感谢使用 UTHM 校园巴士预订系统！" << endl;
    return 0;
}
