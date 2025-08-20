// #include <iostream>
// #include <vector>
// #include <string>
// #include <algorithm> // for transform
// using namespace std;

// // ✅ Convert string to lowercase
// string toLower(const string& str) {
//     string lowerStr = str;
//     transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
//               [](unsigned char c){ return tolower(c); });
//     return lowerStr;
// }

// // ✅ Struct to store crop diseases
// struct Disease {
//     string cropName;          // Which crop this disease affects
//     vector<string> symptoms;  // List of symptom keywords
//     string diseaseName;       // Name of disease
//     string remedy;            // Suggested treatment
// };

// // ✅ Load sample diseases
// vector<Disease> loadDiseases() {
//     vector<Disease> diseases;

//     diseases.push_back({
//         "Rice",
//         {"yellow leaves", "leaf spots", "blight"},
//         "Leaf Blight",
//         "Spray with recommended fungicide, remove affected leaves"
//     });

//     diseases.push_back({
//         "Wheat",
//         {"powdery white spots", "leaf curling"},
//         "Powdery Mildew",
//         "Use sulfur-based fungicide, ensure proper air circulation"
//     });

//     // Add more diseases here...

//     return diseases;
// }

// // ✅ Identify possible disease based on symptoms
// void identifyDisease() {
//     vector<Disease> diseases = loadDiseases();
//     string crop, symptomInput;

//     cout << "🌾 Enter crop name: ";
//     getline(cin, crop);

//     cout << "🦠 Enter observed symptom(s) separated by commas: ";
//     getline(cin, symptomInput);

//     // Convert input to lowercase for matching
//     string symptomsLower = toLower(symptomInput);
//     bool found = false;

//     for (auto& d : diseases) {
//         if (toLower(d.cropName) == toLower(crop)) {
//             for (auto& symptom : d.symptoms) {
//                 if (symptomsLower.find(toLower(symptom)) != string::npos) {
//                     found = true;
//                     cout << "\n✅ Possible Disease: " << d.diseaseName << "\n";
//                     cout << "💡 Remedy: " << d.remedy << "\n";
//                     break;
//                 }
//             }
//         }
//     }

//     if (!found) {
//         cout << "\n❌ No matching disease found. Please consult local agriculture experts.\n";
//     }
// }


// // // to test the code //
// // int main(){

    
// //     identifyDisease();


// //      return 0;

// // }