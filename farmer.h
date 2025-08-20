#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>


using namespace std;

// UserProfile class with password
class UserProfile {
public:
    string name;
    string region;
    string password;

    UserProfile() {}
    UserProfile(const string& n, const string& r, const string& p = "") : name(n), region(r), password(p) {}

    string serialize() const {
        return name + "|" + region + "|" + password;
    }

    static bool deserialize(const string& line, UserProfile& out) {
        size_t firstSep = line.find('|');
        if (firstSep == string::npos) return false;
        size_t secondSep = line.find('|', firstSep + 1);
        if (secondSep == string::npos) return false;

        out.name = line.substr(0, firstSep);
        out.region = line.substr(firstSep + 1, secondSep - firstSep - 1);
        out.password = line.substr(secondSep + 1);
        return true;
    }
};

// UserProfileManager class manages profiles file
class UserProfileManager {
    vector<UserProfile> profiles;
    string filename = "profiles.txt";

public:
    UserProfileManager() { load(); }

    void load() {
        profiles.clear();
        ifstream ifs(filename);
        string line;
        while (getline(ifs, line)) {
            UserProfile up;
            if (UserProfile::deserialize(line, up)) {
                profiles.push_back(up);
            }
        }
    }

    void save() {
        ofstream ofs(filename);
        for (auto& p : profiles) {
            ofs << p.serialize() << "\n";
        }
    }

    vector<UserProfile>& getProfiles() { return profiles; }

    bool addProfile(const UserProfile& p) {
        for (auto& profile : profiles) {
            if (profile.name == p.name) return false; // name already exists
        }
        profiles.push_back(p);
        save();
        return true;
    }

    bool updateProfile(const UserProfile& p) {
        for (auto& profile : profiles) {
            if (profile.name == p.name) {
                profile.region = p.region;
                profile.password = p.password;
                save();
                return true;
            }
        }
        return false;
    }

    UserProfile* findProfile(const string& name) {
        for (auto& p : profiles) {
            if (p.name == name) return &p;
        }
        return nullptr;
    }
};


// Globals (for simplicity)
UserProfileManager profileManager;
UserProfile currentUser;

// Create new profile
bool createProfile() {
    cout << "Enter new profile name: ";
    string name; getline(cin, name);
    if (name.empty()) return false;
    cout << "Enter default region (Terai/Hill/Mountain): ";
    string region; getline(cin, region);
    if (region.empty()) return false;
    cout << "Set a password for this profile: ";
    string password; getline(cin, password);
    if (password.empty()) {
        cout << "Password cannot be empty.\n";
        return false;
    }

    UserProfile newProfile(name, region, password);
    if (!profileManager.addProfile(newProfile)) {
        cout << "Profile name already exists.\n";
        return false;
    }
    currentUser = newProfile;
    cout << "Profile created successfully.\n";
    return true;
}

// Authenticate password for profile
bool authenticateProfile(const UserProfile& profile) {
    cout << "Enter password for " << profile.name << ": ";
    string passAttempt;
    getline(cin, passAttempt);
    if (passAttempt == profile.password) return true;
    cout << "❌ Incorrect password.\n";
    return false;
}

// Select or create profile
bool selectOrCreateProfile() {
    auto& profiles = profileManager.getProfiles();
    if (profiles.empty()) {
        cout << "No user profiles found. Please create one.\n";
        return createProfile();
    }

    cout << "Select a user profile or create a new one:\n";
    int index = 1;
    for (auto& p : profiles) {
        cout << index++ << ". " << p.name << " (Region: " << p.region << ")\n";
    }
    cout << index << ". Create new profile\n";
    cout << "Enter choice: ";
    string choiceStr;
    getline(cin, choiceStr);
    int choice = 0;
    try {
        choice = stoi(choiceStr);
    }
    catch (...) {
        return false;
    }

    if (choice >= 1 && choice < index) {
        UserProfile& selected = profiles[choice - 1];
        if (authenticateProfile(selected)) {
            currentUser = selected;
            cout << "✅ Logged in as " << currentUser.name << " (" << currentUser.region << ")\n";
            return true;
        }
        return false; // password failed
    }
    else if (choice == index) {
        return createProfile();
    }
    return false;
}

