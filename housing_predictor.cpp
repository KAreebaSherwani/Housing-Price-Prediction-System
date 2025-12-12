#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

// Structure to hold housing data
struct HouseData {
    double price;
    double area;
    int bedrooms;
    int bathrooms;
    int stories;
    int mainroad;
    int guestroom;
    int basement;
    int hotwaterheating;
    int airconditioning;
    int parking;
    int prefarea;
    double furnishingstatus;
};

// Structure to hold normalization parameters
struct NormParams {
    vector<double> min;
    vector<double> max;
    double priceMin;
    double priceMax;
};

// ============ INPUT VALIDATION FUNCTIONS ============

// Utility function to trim whitespace from string
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

// Convert string to lowercase
string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

// Validate and get numeric input with range checking
bool getNumericInput(const string& prompt, double& value, double minVal, double maxVal) {
    string input;
    cout << prompt;
    getline(cin, input);
    input = trim(input);
    
    if (input.empty()) {
        cout << "❌ Error: Input cannot be empty!" << endl;
        return false;
    }
    
    // Check if input contains only digits and optional decimal point
    bool hasDecimal = false;
    for (size_t i = 0; i < input.length(); i++) {
        if (input[i] == '.' || input[i] == ',') {
            if (hasDecimal) {
                cout << "❌ Error: Invalid number format (multiple decimal points)!" << endl;
                return false;
            }
            hasDecimal = true;
        } else if (!isdigit(input[i])) {
            cout << "❌ Error: Please enter a valid number (digits only)!" << endl;
            return false;
        }
    }
    
    try {
        value = stod(input);
        
        if (value < minVal || value > maxVal) {
            cout << "❌ Error: Value must be between " << minVal << " and " << maxVal << "!" << endl;
            return false;
        }
        
        return true;
    } catch (...) {
        cout << "❌ Error: Invalid number format!" << endl;
        return false;
    }
}

// Validate and get integer input
bool getIntegerInput(const string& prompt, int& value, int minVal, int maxVal) {
    double tempValue;
    if (!getNumericInput(prompt, tempValue, minVal, maxVal)) {
        return false;
    }
    
    // Check if it's actually an integer
    if (tempValue != static_cast<int>(tempValue)) {
        cout << "❌ Error: Please enter a whole number (no decimals)!" << endl;
        return false;
    }
    
    value = static_cast<int>(tempValue);
    return true;
}

// Validate yes/no input
bool getYesNoInput(const string& prompt, int& value) {
    string input;
    cout << prompt;
    getline(cin, input);
    input = trim(toLower(input));
    
    if (input.empty()) {
        cout << "❌ Error: Input cannot be empty!" << endl;
        return false;
    }
    
    if (input == "yes" || input == "y") {
        value = 1;
        return true;
    } else if (input == "no" || input == "n") {
        value = 0;
        return true;
    } else {
        cout << "❌ Error: Please enter 'yes' or 'no' only!" << endl;
        return false;
    }
}

// Validate furnishing status input
bool getFurnishingInput(const string& prompt, double& value) {
    string input;
    cout << prompt;
    getline(cin, input);
    input = trim(toLower(input));
    
    if (input.empty()) {
        cout << "❌ Error: Input cannot be empty!" << endl;
        return false;
    }
    
    if (input == "furnished" || input == "f") {
        value = 1.0;
        return true;
    } else if (input == "semi-furnished" || input == "semi" || input == "s") {
        value = 0.5;
        return true;
    } else if (input == "unfurnished" || input == "u") {
        value = 0.0;
        return true;
    } else {
        cout << "❌ Error: Please enter 'furnished', 'semi-furnished', or 'unfurnished'!" << endl;
        return false;
    }
}

// ============ ORIGINAL FUNCTIONS ============

// Convert yes/no to 1/0
int yesNoToInt(const string& str) {
    string lower = str;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return (lower == "yes") ? 1 : 0;
}

// Convert furnishing status to numeric
double furnishingToNumeric(const string& str) {
    string lower = str;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if (lower == "furnished") return 1.0;
    if (lower == "semi-furnished") return 0.5;
    return 0.0;
}

// Load and parse CSV data
vector<HouseData> loadCSV(const string& filename) {
    vector<HouseData> data;
    ifstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return data;
    }
    
    string line;
    getline(file, line); // Skip header
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string token;
        HouseData house;
        
        try {
            getline(ss, token, ','); house.price = stod(token);
            getline(ss, token, ','); house.area = stod(token);
            getline(ss, token, ','); house.bedrooms = stoi(token);
            getline(ss, token, ','); house.bathrooms = stoi(token);
            getline(ss, token, ','); house.stories = stoi(token);
            getline(ss, token, ','); house.mainroad = yesNoToInt(token);
            getline(ss, token, ','); house.guestroom = yesNoToInt(token);
            getline(ss, token, ','); house.basement = yesNoToInt(token);
            getline(ss, token, ','); house.hotwaterheating = yesNoToInt(token);
            getline(ss, token, ','); house.airconditioning = yesNoToInt(token);
            getline(ss, token, ','); house.parking = stoi(token);
            getline(ss, token, ','); house.prefarea = yesNoToInt(token);
            getline(ss, token, ','); house.furnishingstatus = furnishingToNumeric(token);
            
            data.push_back(house);
        } catch (...) {
            cerr << "Warning: Skipped invalid line" << endl;
        }
    }
    
    file.close();
    cout << "Loaded " << data.size() << " records from " << filename << endl;
    return data;
}

// Extract features matrix X and target vector y
void extractFeaturesAndTarget(const vector<HouseData>& data, 
                              vector<vector<double>>& X, 
                              vector<double>& y) {
    int m = data.size();
    int n = 12;
    
    X.resize(m, vector<double>(n + 1));
    y.resize(m);
    
    for (int i = 0; i < m; i++) {
        X[i][0] = 1.0; // Bias term
        X[i][1] = data[i].area;
        X[i][2] = data[i].bedrooms;
        X[i][3] = data[i].bathrooms;
        X[i][4] = data[i].stories;
        X[i][5] = data[i].mainroad;
        X[i][6] = data[i].guestroom;
        X[i][7] = data[i].basement;
        X[i][8] = data[i].hotwaterheating;
        X[i][9] = data[i].airconditioning;
        X[i][10] = data[i].parking;
        X[i][11] = data[i].prefarea;
        X[i][12] = data[i].furnishingstatus;
        
        y[i] = data[i].price;
    }
}

// Min-Max normalization (scales to [0, 1])
NormParams normalizeFeatures(vector<vector<double>>& X, vector<double>& y) {
    int m = X.size();
    int n = X[0].size();
    NormParams params;
    params.min.resize(n);
    params.max.resize(n);
    
    // Normalize features (skip bias term at column 0)
    for (int j = 1; j < n; j++) {
        params.min[j] = X[0][j];
        params.max[j] = X[0][j];
        
        for (int i = 0; i < m; i++) {
            if (X[i][j] < params.min[j]) params.min[j] = X[i][j];
            if (X[i][j] > params.max[j]) params.max[j] = X[i][j];
        }
        
        double range = params.max[j] - params.min[j];
        if (range < 1e-10) range = 1.0;
        
        for (int i = 0; i < m; i++) {
            X[i][j] = (X[i][j] - params.min[j]) / range;
        }
    }
    
    // Normalize target (price) to [0, 1]
    params.priceMin = y[0];
    params.priceMax = y[0];
    for (int i = 0; i < m; i++) {
        if (y[i] < params.priceMin) params.priceMin = y[i];
        if (y[i] > params.priceMax) params.priceMax = y[i];
    }
    
    double priceRange = params.priceMax - params.priceMin;
    if (priceRange < 1e-10) priceRange = 1.0;
    
    for (int i = 0; i < m; i++) {
        y[i] = (y[i] - params.priceMin) / priceRange;
    }
    
    return params;
}

// Hypothesis function: h(x) = theta^T * x
vector<double> hypothesis(const vector<vector<double>>& X, const vector<double>& theta) {
    int m = X.size();
    int n = X[0].size();
    vector<double> predictions(m);
    
    for (int i = 0; i < m; i++) {
        double sum = 0.0;
        for (int j = 0; j < n; j++) {
            sum += theta[j] * X[i][j];
        }
        predictions[i] = sum;
    }
    
    return predictions;
}

// Cost function: J(theta) = (1/2m) * sum((h(x) - y)^2)
double computeCost(const vector<vector<double>>& X, 
                   const vector<double>& y, 
                   const vector<double>& theta) {
    int m = X.size();
    vector<double> predictions = hypothesis(X, theta);
    
    double cost = 0.0;
    for (int i = 0; i < m; i++) {
        double error = predictions[i] - y[i];
        cost += error * error;
    }
    
    return cost / (2 * m);
}

// Gradient Descent with adaptive learning rate and early stopping
vector<double> gradientDescent(const vector<vector<double>>& X, 
                               const vector<double>& y,
                               double initialLearningRate,
                               double convergenceThreshold,
                               int maxIterations) {
    int m = X.size();
    int n = X[0].size();
    vector<double> theta(n, 0.0);
    
    double learningRate = initialLearningRate;
    
    cout << "\n=== Starting Gradient Descent ===" << endl;
    cout << "Initial Learning Rate: " << learningRate << endl;
    cout << "Convergence Threshold: " << convergenceThreshold << endl;
    cout << "Max Iterations: " << maxIterations << endl << endl;
    
    int iteration = 0;
    double prevCost = computeCost(X, y, theta);
    int increasingCount = 0;
    
    cout << "Iteration 0 | Cost: " << scientific << setprecision(6) << prevCost << endl;
    
    while (iteration < maxIterations) {
        iteration++;
        
        // Compute predictions
        vector<double> predictions = hypothesis(X, theta);
        
        // Update each parameter using gradient descent
        vector<double> newTheta = theta;
        for (int j = 0; j < n; j++) {
            double gradient = 0.0;
            for (int i = 0; i < m; i++) {
                gradient += (predictions[i] - y[i]) * X[i][j];
            }
            gradient /= m;
            newTheta[j] = theta[j] - learningRate * gradient;
        }
        
        theta = newTheta;
        
        // Compute current cost
        double currentCost = computeCost(X, y, theta);
        
        // Print progress
        if (iteration % 100 == 0) {
            cout << "Iteration " << iteration << " | Cost: " << scientific 
                 << setprecision(6) << currentCost 
                 << " | LR: " << fixed << setprecision(6) << learningRate << endl;
        }
        
        // Check if cost is increasing
        if (currentCost > prevCost) {
            increasingCount++;
            if (increasingCount > 3) {
                learningRate *= 0.5; // Reduce learning rate
                increasingCount = 0;
                if (iteration % 100 != 0) {
                    cout << "Iteration " << iteration << " | Reducing learning rate to: " 
                         << learningRate << endl;
                }
            }
        } else {
            increasingCount = 0;
        }
        
        // Check for convergence (change in cost is very small)
        double costChange = abs(prevCost - currentCost);
        if (costChange < convergenceThreshold) {
            cout << "\n Convergence achieved!" << endl;
            cout << "Cost change: " << scientific << costChange << " < threshold " 
                 << convergenceThreshold << endl;
            cout << "Final Cost: " << currentCost << endl;
            cout << "Total Iterations: " << iteration << endl;
            break;
        }
        
        prevCost = currentCost;
    }
    
    if (iteration >= maxIterations) {
        cout << "\n⚠ Reached maximum iterations." << endl;
        cout << "Final Cost: " << computeCost(X, y, theta) << endl;
    }
    
    return theta;
}

// Save model parameters
void saveModel(const vector<double>& theta, const NormParams& params, const string& filename) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Error: Could not save model to " << filename << endl;
        return;
    }
    
    file << "THETA\n";
    for (double t : theta) {
        file << setprecision(15) << t << "\n";
    }
    
    file << "MIN\n";
    for (double m : params.min) {
        file << setprecision(15) << m << "\n";
    }
    
    file << "MAX\n";
    for (double m : params.max) {
        file << setprecision(15) << m << "\n";
    }
    
    file << "PRICE_MIN\n" << setprecision(15) << params.priceMin << "\n";
    file << "PRICE_MAX\n" << setprecision(15) << params.priceMax << "\n";
    
    file.close();
    cout << "\n Model saved to " << filename << endl;
}

// User input and prediction WITH VALIDATION
void makePrediction(const vector<double>& theta, const NormParams& params) {
    cout << "\n=== Make a Prediction ===" << endl;
    
    double area;
    int bedrooms, bathrooms, stories, parking;
    int mainroad, guestroom, basement, hotwaterheating, airconditioning, prefarea;
    double furnishing;
    
    // Get Area with validation
    while (!getNumericInput("Enter Area (sq ft): ", area, 500, 50000)) {
        cout << "Try again.\n" << endl;
    }
    
    // Get Bedrooms with validation
    while (!getIntegerInput("Enter Bedrooms: ", bedrooms, 1, 10)) {
        cout << "Try again.\n" << endl;
    }
    
    // Get Bathrooms with validation
    while (!getIntegerInput("Enter Bathrooms: ", bathrooms, 1, 10)) {
        cout << "Try again.\n" << endl;
    }
    
    // Get Stories with validation
    while (!getIntegerInput("Enter Stories: ", stories, 1, 5)) {
        cout << "Try again.\n" << endl;
    }
    
    // Get Yes/No inputs with validation
    while (!getYesNoInput("Enter Mainroad (yes/no): ", mainroad)) {
        cout << "Try again.\n" << endl;
    }
    
    while (!getYesNoInput("Enter Guestroom (yes/no): ", guestroom)) {
        cout << "Try again.\n" << endl;
    }
    
    while (!getYesNoInput("Enter Basement (yes/no): ", basement)) {
        cout << "Try again.\n" << endl;
    }
    
    while (!getYesNoInput("Enter Hot Water Heating (yes/no): ", hotwaterheating)) {
        cout << "Try again.\n" << endl;
    }
    
    while (!getYesNoInput("Enter Air Conditioning (yes/no): ", airconditioning)) {
        cout << "Try again.\n" << endl;
    }
    
    // Get Parking spaces (integer) with validation
    while (!getIntegerInput("Enter Parking spaces: ", parking, 0, 5)) {
        cout << "Try again.\n" << endl;
    }
    
    while (!getYesNoInput("Enter Preferred Area (yes/no): ", prefarea)) {
        cout << "Try again.\n" << endl;
    }
    
    // Get Furnishing Status with validation
    while (!getFurnishingInput("Enter Furnishing Status (furnished/semi-furnished/unfurnished): ", furnishing)) {
        cout << "Try again.\n" << endl;
    }
    
    // Create feature vector
    vector<double> features(13);
    features[0] = 1.0; // Bias
    features[1] = area;
    features[2] = bedrooms;
    features[3] = bathrooms;
    features[4] = stories;
    features[5] = mainroad;
    features[6] = guestroom;
    features[7] = basement;
    features[8] = hotwaterheating;
    features[9] = airconditioning;
    features[10] = parking;
    features[11] = prefarea;
    features[12] = furnishing;
    
    // Normalize features (skip bias)
    for (int j = 1; j < 13; j++) {
        double range = params.max[j] - params.min[j];
        if (range < 1e-10) range = 1.0;
        features[j] = (features[j] - params.min[j]) / range;
    }
    
    // Make prediction (normalized)
    double normalizedPrediction = 0.0;
    for (int j = 0; j < 13; j++) {
        normalizedPrediction += theta[j] * features[j];
    }
    
    // Denormalize prediction back to original price scale
    double priceRange = params.priceMax - params.priceMin;
    double actualPrice = (normalizedPrediction * priceRange) + params.priceMin;
    
    cout << "\n=== Prediction Result ===" << endl;
    cout << "Predicted Price: $" << fixed << setprecision(2) << actualPrice << endl;
}

int main() {
    cout << "========================================" << endl;
    cout << "  HOUSING PRICE PREDICTION SYSTEM" << endl;
    cout << "  Linear Regression with Gradient Descent" << endl;
    cout << "========================================\n" << endl;
    
    // Load data
    vector<HouseData> data = loadCSV("housing.csv");
    if (data.empty()) {
        cerr << "Error: No data loaded. Exiting." << endl;
        return 1;
    }
    
    // Extract features and target
    vector<vector<double>> X;
    vector<double> y;
    extractFeaturesAndTarget(data, X, y);
    
    // Normalize features and target
    cout << "\nNormalizing features and target..." << endl;
    NormParams params = normalizeFeatures(X, y);
    
    // Train model using gradient descent
    double learningRate = 0.1;
    double convergenceThreshold = 1e-8;
    int maxIterations = 10000;
    
    vector<double> theta = gradientDescent(X, y, learningRate, convergenceThreshold, maxIterations);
    
    // Save trained model
    saveModel(theta, params, "model.txt");
    
    // Make predictions with proper input validation
    string choice;
    do {
        makePrediction(theta, params);
        
        // Validate continue choice
        bool validChoice = false;
        while (!validChoice) {
            cout << "\nMake another prediction? (y/n): ";
            getline(cin, choice);
            choice = trim(toLower(choice));
            
            if (choice == "y" || choice == "yes" || choice == "n" || choice == "no") {
                validChoice = true;
            } else {
                cout << "❌ Error: Please enter 'y' or 'n' only!" << endl;
            }
        }
        
    } while (choice == "y" || choice == "yes");
    
    cout << "\nThank you for using the Housing Price Prediction System!" << endl;
    
    return 0;
}
