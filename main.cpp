#include <iostream>
#include <set>
#include <string>
#include <iomanip>  // for setprecision
#include "function.h"
#include "function.cpp"
#include"farmer.h"
#include"disease_vision.cpp"

//    Application (Menu + glue)
//    ------------------------------ */
class KisaanApp {
    CropDatabase cropsDb;
    DiseaseDatabase diseaseDb;
    AdminManager admin;
    SeedDatabase seedDb;
    UserProfileManager  profileManager; 
    UserProfile currentUser;
public:
    KisaanApp(): 
    cropsDb("crops.txt"), 
    diseaseDb("disease.txt"), 
    admin("admins.txt"), 
    seedDb("seeds.txt")
     
    {}

   

    // to clear the screen on run time //
    void clearScreen(){
        system("clear");
        
    }
 void banner() {
        cout << R"(
 __  ___  __       _______.   __    __       ___        __      _
|  |/  / |  |     /       |  |  |  |  |     /   \      |  | \  | |
|  '  /  |  |    |   (----`  |  |__|  |    /  ^  \     |  |\ \ | |
|    <   |  |     \  \       |   __   |   /  /_\  \    |  | \ \| |
|  .  \  |  | .----)  |      |  |  |  |  /  _____  \   |  |  \   |
|__|\__\ |__| |_______/      |__|  |__| /__/     \__\  |__|   \_ |

     ___           _______.     _______. __       _______.___________.    ___      .__   __. .___________.
    /   \         /       |    /       ||  |     /       |           |   /   \     |  \ |  | |           |
   /  ^  \       |   (----`   |   (----`|  |    |   (----`---|  |----`  /  ^  \    |   \|  | `---|  |----`
  /  /_\  \       \   \        \   \    |  |     \   \       |  |      /  /_\  \   |  . `  |     |  |     
 /  _____  \  .----)   |   .----)   |   |  | .----)   |      |  |     /  _____  \  |  |\   |     |  |     
/__/     \__\ |_______/    |_______/    |__| |_______/       |__|    /__/     \__\ |__| \__|     |__|

🌱 Welcome to Kisaan Assistant – Offline Crop Advisor 🇳🇵
)" << "\n";
    }


    // to run all the function smoothly //

  void run() {
    clearScreen();

      banner();

    while (true) {
        cout << "\nMain Menu:\n";
        cout << "1. Farmer Login\n";
        cout << "2. Admin Mode\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        string input;
        getline(cin, input);
        int choice = -1;
        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid input.\n";
            continue;
        }

        if (choice == 1) {
               
            
         if (selectOrCreateProfile()){
             cout<<"you are in farmer section :";
                farmerMenu();
            }
            else {
                cout << "Login or profile creation failed.\n";
            }
        } else if (choice == 2) {
            cout<<"You are in admin Mode \n please Enter your username and password \n";
            adminMode();
        } else if (choice == 0) {
            cout << "Thank for using KISHAN ASSISTANT !\n";
              cout<<"Please visit again !\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

// it shows the farmer menu like 
// after login into the farmer mode it option like  Crop Recommendation,
   void farmerMenu() {
    Crop c;
    int choice = -1;
    while (choice != 0) {
        cout << "\n--- Farmer Menu ---\n";
        cout << "1. Enter the Crops'Name you wnat to know about:\n";
        cout << "2. Enter the sysmptoms in your crops:\n";
        cout << "3. Estimate seed for your land :\n";
        cout << "4. तस्वीरबाट रोग पहिचान (Image)\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        string input;
        getline(cin, input);
        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid input.\n";
            continue;
        }

        switch(choice) {
            case 1:
                farmerModeFilteredByRegion(c.name);
                break;
            case 2:
                identifyDiseaseCLI();
                break;
            case 3:
                estimateSeedCLI();
                break;
//             case 4: {
//                   std::string imgPath;
//                     cout << "तस्वीरको path दिनुहोस्: ";
//                      getline(cin, imgPath);
//                               // Call a thin wrapper that invokes ONNX predict and prints top-1/top-3
//                     runImageDiseaseDetect("artifacts_pytorch/model.onnx", "artifacts_pytorch/labels.txt", imgPath);
//                    break;
// }
            case 0:
                cout << "Logging out farmer...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    }
}


void farmerModeFilteredByRegion(const string& name ) {
    auto allCrops = cropsDb.all();
    bool found = false;
    Crop c;

    cout<<"Enter the Crops name you want to plant:"<<endl;
    cin>>c.name ;

    cout << "\nDetails of Crops "<<c.name<< "\n";
    for (auto &c : allCrops) {
        if (Util::toLower(c.name) == Util::toLower(name)) {
            found = true;
            cout << " - " << c.name 
            << "\nRegion:" << c.region
            << " \nSeason: " << c.season 
            << "\nPlanting Month:" << c.plantingMonth
            << "\nFertilizer:"<<c.fertilizer
            <<"\nWtering:"<<c.watering
            <<"\nHarvesting Time :"<<c.harvestTime;
        }
    }
    if (!found) cout << "No crops found for this region.\n";
}


    // farmer mode //

      void farmerMode() {
    cout << " ................ YOU ARE LOGIN AS A FARMER ....................\n";

    if (!selectOrCreateProfile()) {
        cout << "Failed to select or create profile.\n";
        return;
    }

    string region = currentUser.region;
    cout << "Your saved region is: " << region << "\n";
    cout << "Press Enter to use saved region or type new region: ";
    string inputRegion;
    getline(cin, inputRegion);
    if (!inputRegion.empty()) {
        region = inputRegion;
        currentUser.region = region;
        profileManager.updateProfile(currentUser);
    }

    string season;
    cout << "Enter Season (Summer/Monsoon/Winter): ";
    getline(cin, season);

    auto allCrops = cropsDb.all();
    bool found = false;
    cout << "\nRecommendations:\n";
    for (auto &c : allCrops) {
        if (Util::toLower(c.region) == Util::toLower(region) &&
            Util::toLower(c.season) == Util::toLower(season)) {
            found = true;
            cout << " - " << c.name << " | Region: " << c.region
                 << " | Fertilizer: " << c.fertilizer << " | Watering: " << c.watering << "\n";
        }
    }
    if (!found) cout << "❌ No recommendation found for that region and season.\n";
}

    

    void registerAdminCLI() {
        string user, pass;
        cout << "New Admin Username: ";
        getline(cin, user);
        cout << "New Admin Password: ";
        getline(cin, pass);
        if (admin.registerAdmin(user, pass)) cout << "✅ Admin registered.\n";
        else cout << "❌ Failed to register admin.\n";
    }

    void adminMode() {
        string user, pass;
        cout << "Admin Username: ";
        getline(cin, user);
        cout << "Admin Password: ";
        getline(cin, pass);
        if (!admin.authenticate(user, pass)) {
            cout << "❌ Invalid username or password.\n";
            return;
        }
        cout << "✅ Login successful.\n";
        int achoice = -1;
        while (achoice != 0) {
            cout << "\n👨‍💼 Admin Panel:\n";
            cout << "1. Add New Crop\n";
            cout << "2. View All Crops\n";
            cout << "3. Edit Existing Crop\n";
            cout << "4. Delete Crop\n";
            cout << "5. Update Disease Database\n";
            cout << "0. Logout\n";
            cout << ">> ";
            if (!(cin >> achoice)) { cin.clear(); string skip; getline(cin,skip); cout<<"Invalid\n"; continue;}
            cin.get();
            switch (achoice) {
                case 1: adminAddCrop(); break;
                case 2: adminViewCrops(); break;
                case 3: adminEditCrop(); break;
                case 4: adminDeleteCrop(); break;
                case 5: adminUpdateDisease(); break;
                case 0: cout << "🔒 Logging out...\n"; break;
                default: cout << "❌ Invalid choice.\n";
            }
        }
    }

    void adminAddCrop() {
        Crop c;
        cout << "Enter Crop Name: "; getline(cin, c.name);
        cout << "Region (Terai/Hill/Mountain): "; getline(cin, c.region);
        cout << "Season (Summer/Monsoon/Winter): "; getline(cin, c.season);
        cout << "Planting Month: "; getline(cin, c.plantingMonth);
        cout << "Fertilizer: "; getline(cin, c.fertilizer);
        cout << "Watering: "; getline(cin, c.watering);
        cout << "Harvest Time: "; getline(cin, c.harvestTime);
        cout << "Enter recommended seed rate (e.g., 2.5 kg per kattha): "; getline(cin, c.seedRate);
        cout << "Enter numeric seed rate (kg per kattha): "; string tmp; getline(cin,tmp);
        try { c.seedKgPerKattha = stof(tmp); } catch(...) { c.seedKgPerKattha = 0.0f; }
        cropsDb.append(c);
        cout << "✅ Crop added successfully.\n";
    }

    void adminViewCrops() {
        auto all = cropsDb.all();
        cout << "\n📋 Available Crops:\n";
        for (auto &c : all) {
            cout << "---------------------------------\n";
            cout << "Crop: " << c.name << "\nRegion: " << c.region << "\nSeason: " << c.season
                 << "\nPlanting: " << c.plantingMonth << "\nFertilizer: " << c.fertilizer
                 << "\nWatering: " << c.watering << "\nHarvest: " << c.harvestTime
                 << "\nSeed Rate: " << c.seedRate << " (" << c.seedKgPerKattha << " kg/kattha)\n";
        }
    }

    void adminEditCrop() {
        string name;
        cout << "Enter crop name to edit: "; getline(cin, name);
        Crop c;
        bool found = cropsDb.find(Util::toLower(name), c);
        if (!found) {
            cout << "❌ Crop not found.\n";
            return;
        }
        cout << "Editing " << c.name << " (leave blank to keep existing)\n";
        string in;
        cout << "Region ("<<c.region<<"): "; getline(cin, in); if(!in.empty()) c.region=in;
        cout << "Season ("<<c.season<<"): "; getline(cin, in); if(!in.empty()) c.season=in;
        cout << "PlantingMonth ("<<c.plantingMonth<<"): "; getline(cin, in); if(!in.empty()) c.plantingMonth=in;
        cout << "Fertilizer ("<<c.fertilizer<<"): "; getline(cin, in); if(!in.empty()) c.fertilizer=in;
        cout << "Watering ("<<c.watering<<"): "; getline(cin, in); if(!in.empty()) c.watering=in;
        cout << "HarvestTime ("<<c.harvestTime<<"): "; getline(cin, in); if(!in.empty()) c.harvestTime=in;
        cout << "SeedRate ("<<c.seedRate<<"): "; getline(cin, in); if(!in.empty()) c.seedRate=in;
        cout << "SeedKgPerKattha ("<<c.seedKgPerKattha<<"): "; getline(cin, in); if(!in.empty()) {
            try { c.seedKgPerKattha = stof(in); } catch(...) {}
        }
        if (cropsDb.edit(Util::toLower(name), c)) cout << "✅ Crop updated.\n";
        else cout << "❌ Could not update crop.\n";
    }

    void adminDeleteCrop() {
        string name; cout << "Enter crop name to delete: "; getline(cin, name);
        if (cropsDb.remove(Util::toLower(name)))
        {
             cout << "✅ Crop deleted.\n";
        }
        else
        {
             cout << "❌ Crop not found.\n";
        }
    }


    void adminUpdateDisease() {
        cout << "Add new disease entry to disease.txt (format: crop|sym1,sym2|diseaseName|remedy)\n";
        string crop, syms, dn, remedy;
        cout << "Crop name: "; getline(cin, crop);
        cout << "Symptoms (comma separated): "; getline(cin, syms);
        cout << "Disease name: "; getline(cin, dn);
        cout << "Remedy: "; getline(cin, remedy);
        Disease d;
        d.cropName = crop;
        d.symptomsLower = Util::splitLower(syms, ',');
        d.diseaseName = dn;
        d.remedy = remedy;
        if (diseaseDb.append(d)) {
            
            cout << "✅ Disease added.\n";
        }

        else
        { 
            
            cout << "❌ Failed to add disease.\n";
        }
    }

    void estimateSeedCLI() {
        cout << "🌾 Enter crop name to estimate seed for: ";
        string crop; getline(cin, crop);
        string cropLower = Util::toLower(crop);

        string seedRateText;
        float seedKgPerKattha = 0.0f;
        bool found = seedDb.lookup(cropLower, seedRateText, seedKgPerKattha);

        if (!found) {
            cout << "❌ Crop not found in seeds database.\n";
            auto av = seedDb.availableCrops();
            if (!av.empty()) {
                cout << "Available crops:\n";
                for (auto &c : av) cout << " - " << c << "\n";
            }
            return;
        }

        cout << "🌱 " << seedRateText << "\n";
        if (seedKgPerKattha > 0) {
            cout << "Enter land area in kattha: ";
            string s; getline(cin, s);
            float area = 0;
            try { area = stof(s); } catch(...) { cout << "Invalid area.\n"; return; }
            float total = seedKgPerKattha * area;
            cout << "🧮 Estimated seed required: " << fixed << setprecision(2) << total << " kg\n";
        } else {
            cout << "(No numeric seed-rate available for calculation.)\n";
        }
    }

    void identifyDiseaseCLI() {
        cout << "🌾 Enter crop name: "; string crop; getline(cin, crop);
        string cropLower = Util::toLower(crop);
        auto avail = diseaseDb.availableCrops();
        if (avail.find(cropLower) == avail.end()) {
            cout << "❗ Crop not found in disease DB. Available crops include:\n";
            for (auto &c : avail) cout << " - " << c << "\n";
            return;
        }
        cout << "🦠 Enter observed symptom(s) separated by commas: "; string syms; getline(cin, syms);
        auto inputSymptoms = Util::splitLower(syms, ',');
        auto diseases = diseaseDb.forCrop(cropLower);
        bool any = false;
        for (auto &d : diseases) {
            int matches = 0;
            for (auto &us : inputSymptoms) {
                for (auto &ks : d.symptomsLower) {
                    if (us.find(ks) != string::npos || ks.find(us) != string::npos) matches++;
                }
            }
            if (matches > 0) {
                cout << "\n✅ Possible Disease: " << d.diseaseName << "\n";
                cout << "Remedy: " << d.remedy << "\n";
                any = true;
            }
        }
        if (!any) cout << "❌ No matching disease found. Please consult local experts.\n";
    }
};


// void runImageDiseaseDetect(const string& modelPath, const string& labelsPath, const string& imgPath) {
//     // Load labels
//     vector<string> labels;
//     ifstream infile(labelsPath);
//     string line;
//     while (getline(infile, line)) {
//         labels.push_back(line);
//     }

//     // ONNX environment
//     Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "kisaan");
//     Ort::SessionOptions session_options;
//     Ort::Session session(env, modelPath.c_str(), session_options);

//     // Load and preprocess image
//     cv::Mat img = cv::imread(imgPath);
//     if (img.empty()) {
//         cerr << "Error: Cannot read image " << imgPath << endl;
//         return;
//     }
//     cv::resize(img, img, cv::Size(128, 128));
//     img.convertTo(img, CV_32F, 1.0/255);

//     // Convert to tensor (CHW format)
//     vector<float> input_tensor_values;
//     for (int c = 0; c < 3; c++) {
//         for (int i = 0; i < 128; i++) {
//             for (int j = 0; j < 128; j++) {
//                 input_tensor_values.push_back(img.at<cv::Vec3f>(i, j)[c]);
//             }
//         }
//     }

//     array<int64_t, 4> input_shape{1, 3, 128, 128};
//     Ort::MemoryInfo memory_info = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeCPU);
//     Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
//         memory_info, input_tensor_values.data(), input_tensor_values.size(), input_shape.data(), 4);

//     // Run inference
//     const char* input_names[] = {"input"};   // Check input name of your model
//     const char* output_names[] = {"output"}; // Check output name of your model
//     auto output_tensors = session.Run(
//         Ort::RunOptions{nullptr}, input_names, &input_tensor, 1, output_names, 1);

//     // Get result
//     float* scores = output_tensors.front().GetTensorMutableData<float>();
//     int num_classes = labels.size();
//     int predicted_class = max_element(scores, scores + num_classes) - scores;

//     cout << "Prediction: " << labels[predicted_class] << endl;
// }


int main(){
    KisaanApp app;
    app.run();


    return 0;


}