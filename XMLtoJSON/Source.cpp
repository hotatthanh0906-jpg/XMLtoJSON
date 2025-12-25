#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;


// 1. Interfaces & Adaptee (Các lớp cơ sở và thư viện có sẵn)


// Giao diện cung cấp dữ liệu XML (Adaptee Interface)
class IXMLStockDataProvider {
public:
    virtual ~IXMLStockDataProvider() = default;
    virtual string getXMLStockHistory() = 0;
    virtual string getXMLStockInfo() = 0;
    virtual string getXMLMetadata() = 0;
};

// Thư viện phân tích JSON (Adaptee - Thư viện bên thứ 3)
class AnalyticsLibraryJSON {
public:
    void analyzeStockInfoJSON(const string& stockJson) {
        cout << "Analyzing JSON: " << stockJson << endl;
    }

    void analyzeHistoryJSON(const string& historyJson) {
        cout << "Analyzing History JSON <" << historyJson << ">" << endl;
    }

    void analyzeMetadataJSON(const string& metadataJson) {
        cout << "Analyzing Metadata JSON (" << metadataJson << ")" << endl;
    }
};

// Giao diện mục tiêu mà Client mong muốn sử dụng (Target Interface)
class IStockAnalytics {
public:
    virtual ~IStockAnalytics() = default;
    virtual void processStockInfo() = 0;
    virtual void processHistory() = 0;
    virtual void processMetadata() = 0;
};


// 2. Concrete Implementation (Triển khai cụ thể)


// Lớp cung cấp dữ liệu thực tế từ Nasdaq
class NasdaqXMLProvider : public IXMLStockDataProvider {
public:
    string getXMLStockInfo() override {
        return "<stock><symbol>APPL</symbol><price>190.5</price><timestamp>2025-05-02</timestamp></stock>";
    }
    string getXMLStockHistory() override {
        return "<history>"
            "<entry><price>180.5</price><date>2025-04-10</date></entry>"
            "<entry><price>185.0</price><date>2025-04-20</date></entry>"
            "</history>";
    }
    string getXMLMetadata() override {
        return "<metadata><provider>Nasdaq</provider><market>US</market></metadata>";
    }
};


// 3. Adapter (Bộ chuyển đổi từ XML sang JSON)


class StockDataAdapter : public IStockAnalytics {
private:
    IXMLStockDataProvider* provider;
    AnalyticsLibraryJSON* analytics;

    // Các hàm helper để chuyển đổi định dạng
    string convertStockInfoXMLToJSON(const string& xml) {
        string json = "{";
        auto pos1 = xml.find("<symbol>");
        auto pos2 = xml.find("</symbol>");
        if (pos1 != string::npos) json += "\"symbol\":\"" + xml.substr(pos1 + 8, pos2 - pos1 - 8) + "\",";

        pos1 = xml.find("<price>");
        pos2 = xml.find("</price>");
        if (pos1 != string::npos) json += "\"price\":" + xml.substr(pos1 + 7, pos2 - pos1 - 7) + ",";

        pos1 = xml.find("<timestamp>");
        pos2 = xml.find("</timestamp>");
        if (pos1 != string::npos) json += "\"timestamp\":\"" + xml.substr(pos1 + 11, pos2 - pos1 - 11) + "\"";

        json += "}";
        return json;
    }

    string convertHistoryXMLToJSON(const string& xml) {
        string json = "[";
        size_t pos = 0;
        while ((pos = xml.find("<entry>", pos)) != string::npos) {
            size_t end = xml.find("</entry>", pos);
            string entry = xml.substr(pos, end - pos);

            size_t p1 = entry.find("<price>");
            size_t p2 = entry.find("</price>");
            string price = entry.substr(p1 + 7, p2 - p1 - 7);

            p1 = entry.find("<date>");
            p2 = entry.find("</date>");
            string date = entry.substr(p1 + 6, p2 - p1 - 6);

            json += "{\"price\":" + price + ",\"date\":\"" + date + "\"},";
            pos = end + 8;
        }
        if (json.back() == ',') json.pop_back();
        json += "]";
        return json;
    }

    string convertMetadataXMLToJSON(const string& xml) {
        string json = "{";
        size_t pos1 = xml.find("<provider>");
        size_t pos2 = xml.find("</provider>");
        if (pos1 != string::npos) json += "\"provider\":\"" + xml.substr(pos1 + 10, pos2 - pos1 - 10) + "\",";

        pos1 = xml.find("<market>");
        pos2 = xml.find("</market>");
        if (pos1 != string::npos) json += "\"market\":\"" + xml.substr(pos1 + 8, pos2 - pos1 - 8) + "\"";

        json += "}";
        return json;
    }

public:
    StockDataAdapter(IXMLStockDataProvider* p, AnalyticsLibraryJSON* a)
        : provider(p), analytics(a) {}

    void processStockInfo() override {
        string xml = provider->getXMLStockInfo();
        string json = convertStockInfoXMLToJSON(xml);
        analytics->analyzeStockInfoJSON(json);
    }

    void processHistory() override {
        string xml = provider->getXMLStockHistory();
        string json = convertHistoryXMLToJSON(xml);
        analytics->analyzeHistoryJSON(json);
    }

    void processMetadata() override {
        string xml = provider->getXMLMetadata();
        string json = convertMetadataXMLToJSON(xml);
        analytics->analyzeMetadataJSON(json);
    }
};


// 4. Main Function (Client)


int main() {
    // . Khởi tạo các thành phần gốc
    NasdaqXMLProvider provider;
    AnalyticsLibraryJSON analytics;

    // Sử dụng Adapter để kết nối hai thành phần không tương thích
    StockDataAdapter adapter(&provider, &analytics);

    //  Client gọi thông qua giao diện Adapter
    cout << "--- Stock Analysis Report ---" << endl;
    adapter.processStockInfo();
    adapter.processHistory();
    adapter.processMetadata();

    return 0;
}