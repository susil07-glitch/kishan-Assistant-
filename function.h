#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

/* ------------------------------
   Utility
   ------------------------------ */
struct Util {
    static string toLower(const string& s) {
        string r = s;
        transform(r.begin(), r.end(), r.begin(), [](unsigned char c){ return tolower(c); });
        return r;
    }

    // safe getline after using >> or others
    static void safeGetline(string &out) {
        if (cin.peek() == '\n') cin.get();
        getline(cin, out);
    }

    static vector<string> splitLower(const string& s, char delimiter) {
        vector<string> tokens;
        string cur;
        istringstream iss(s);
        while (getline(iss, cur, delimiter)) {
            // trim whitespace
            size_t a = cur.find_first_not_of(" \t\r\n");
            size_t b = cur.find_last_not_of(" \t\r\n");
            if (a==string::npos) tokens.push_back("");
            else tokens.push_back(toLower(cur.substr(a, b-a+1)));
        }
        return tokens;
    }
};

/* ------------------------------
   Crop model + CropDatabase (file: crops.txt)
   Format per crop (11 lines):
   name
   region
   season
   plantingMonth
   fertilizer
   watering
   harvestTime
   pestName
   pestControl
   seedRate (text)
   seedKgPerKattha (numeric)
   ------------------------------ */
class Crop {
public:
    string name, region, season, plantingMonth, fertilizer, watering, harvestTime;
    string pestName, pestControl;
    string seedRate; // descriptive
    float seedKgPerKattha = 0.0f;

    string serializeBlock() const {
        ostringstream oss;
        oss << name << "\n"
            << region << "\n"
            << season << "\n"
            << plantingMonth << "\n"
            << fertilizer << "\n"
            << watering << "\n"
            << harvestTime << "\n"
            << pestName << "\n"
            << pestControl << "\n"
            << seedRate << "\n"
            << seedKgPerKattha << "\n";
        return oss.str();
    }

    static bool deserializeBlock(ifstream &ifs, Crop &out) {
        // reads 11 lines (last numeric)
        string temp;
        if (!getline(ifs, out.name)) return false;
        getline(ifs, out.region);
        getline(ifs, out.season);
        getline(ifs, out.plantingMonth);
        getline(ifs, out.fertilizer);
        getline(ifs, out.watering);
        getline(ifs, out.harvestTime);
        getline(ifs, out.pestName);
        getline(ifs, out.pestControl);
        getline(ifs, out.seedRate);
        if (!getline(ifs, temp)) return false;
        try {
            out.seedKgPerKattha = stof(temp);
        } catch(...) {
            out.seedKgPerKattha = 0.0f;
        }
        return true;
    }
};

class CropDatabase {
    vector<Crop> crops;
    string filename;
public:
    CropDatabase(const string& fname = "crops.txt") : filename(fname) {
        load();
    }

    void load() {
        crops.clear();
        ifstream ifs(filename);
        if (!ifs) return;
        Crop c;
        while (Crop::deserializeBlock(ifs, c)) {
            crops.push_back(c);
            if (ifs.peek()=='\n') { string tmp; getline(ifs,tmp); }
        }
        ifs.close();
    }

    void saveAll() {
        ofstream ofs(filename);
        for (const auto &c : crops) {
            ofs << c.serializeBlock();
        }
        ofs.close();
    }

    void append(const Crop& c) {
        ofstream ofs(filename, ios::app);
        if (!ofs) {
            cerr << "Unable to open " << filename << " for appending.\n";
            return;
        }
        ofs << c.serializeBlock();
        ofs.close();
        crops.push_back(c);
    }

    vector<Crop> all() const { return crops; }

    bool edit(const string& nameLower, const Crop& newCrop) {
        for (auto &c : crops) {
            if (Util::toLower(c.name) == nameLower) {
                c = newCrop;
                saveAll();
                return true;
            }
        }
        return false;
    }

    bool remove(const string& nameLower) {
        auto it = remove_if(crops.begin(), crops.end(), [&](const Crop& c){
            return Util::toLower(c.name) == nameLower;
        });
        if (it != crops.end()) {
            crops.erase(it, crops.end());
            saveAll();
            return true;
        }
        return false;
    }

    // Instead of optional<Crop>, returns bool success and output parameter crop
    bool find(const string& nameLower, Crop &outCrop) const {
        for (auto &c : crops) {
            if (Util::toLower(c.name) == nameLower) {
                outCrop = c;
                return true;
            }
        }
        return false;
    }
};

/* ------------------------------
   Disease model + DiseaseDatabase (file: disease.txt)
   We will use line-based pipe format:
   crop|symptom1,symptom2|diseaseName|remedy
   ------------------------------ */
struct Disease {
    string cropName;
    vector<string> symptomsLower; // stored lowercased
    string diseaseName;
    string remedy;
};

class DiseaseDatabase {
    vector<Disease> list;
    string filename;
public:
    DiseaseDatabase(const string& fname = "disease.txt") : filename(fname) { load(); }

    void load() {
        list.clear();
        ifstream ifs(filename);
        if (!ifs) return;
        string line;
        while (getline(ifs, line)) {
            if (line.size()==0) continue;
            // parse by pipe
            vector<string> parts;
            string cur; istringstream iss(line);
            while (getline(iss, cur, '|')) parts.push_back(cur);
            if (parts.size() < 4) continue;
            Disease d;
            d.cropName = parts[0];
            // split symptoms
            d.symptomsLower = Util::splitLower(parts[1], ',');
            d.diseaseName = parts[2];
            d.remedy = parts[3];
            list.push_back(d);
        }
    }

    bool append(const Disease& d) {
        ofstream ofs(filename, ios::app);
        if (!ofs) return false;
        string symJoined;
        for (size_t i=0;i<d.symptomsLower.size();++i) {
            if (i) symJoined += ",";
            symJoined += d.symptomsLower[i];
        }
        ofs << d.cropName << "|" << symJoined << "|" << d.diseaseName << "|" << d.remedy << "\n";
        ofs.close();
        list.push_back(d);
        return true;
    }

    vector<Disease> forCrop(const string& cropLower) const {
        vector<Disease> out;
        for (auto &d : list) {
            if (Util::toLower(d.cropName) == cropLower) out.push_back(d);
        }
        return out;
    }

    set<string> availableCrops() const {
        set<string> s;
        for (auto &d : list) s.insert(Util::toLower(d.cropName));
        return s;
    }
};

/* ------------------------------
   Admin manager (file: admins.txt)
   format: username password (space-separated)
   ------------------------------ */
class AdminManager {
    string filename;
public:
    AdminManager(const string& fname = "admins.txt") : filename(fname) {}

    bool authenticate(const string& username, const string& password) {
        ifstream ifs(filename);
        if (!ifs) return false;
        string u,p;
        while (ifs >> u >> p) {
            if (u==username && p==password) return true;
        }
        return false;
    }

    bool registerAdmin(const string& username, const string& password) {
        ofstream ofs(filename, ios::app);
        if (!ofs) return false;
        ofs << username << " " << password << "\n";
        return true;
    }

    bool existsFile() const {
        ifstream ifs(filename);
        return bool(ifs);
    }
};

/* ------------------------------
   Seeds simple database (file: seeds.txt)
   format per line: Crop|seedRateText|seedKgPerKattha (optional)
   e.g. Rice|2.5 kg per kattha|2.5
   ------------------------------ */
class SeedDatabase {
    string filename;
public:
    SeedDatabase(const string& fname = "seeds.txt") : filename(fname) {}

    // Instead of optional<pair<string,float>>, returns bool success and outputs the pair by reference
    bool lookup(const string& cropLower, string &seedRateText, float &seedKgPerKattha) const {
        ifstream ifs(filename);
        if (!ifs) return false;
        string line;
        while (getline(ifs, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string cropName, textRate, numericStr;
            if (!getline(ss, cropName, '|')) continue;
            if (!getline(ss, textRate, '|')) continue;
            if (!getline(ss, numericStr)) numericStr="";
            if (Util::toLower(cropName) == cropLower) {
                float val = 0.0f;
                if (!numericStr.empty()) {
                    try { val = stof(numericStr); } catch(...) { val = 0.0f; }
                }
                seedRateText = textRate;
                seedKgPerKattha = val;
                return true;
            }
        }
        return false;
    }

    vector<string> availableCrops() const {
        set<string> s;
        ifstream ifs(filename);
        string line;
        while (getline(ifs, line)) {
            if (line.empty()) continue;
            string cropName;
            stringstream ss(line);
            if (getline(ss, cropName, '|')) s.insert(Util::toLower(cropName));
        }
        return vector<string>(s.begin(), s.end());
    }
};
