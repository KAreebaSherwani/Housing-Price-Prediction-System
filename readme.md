🏡 Housing Price Prediction System

C++ • Linear Regression • Gradient Descent • CSV Loader • Model Persistence

A production-ready implementation of **Multiple Linear Regression** in C++.
This project trains a housing price prediction model using **gradient descent**, normalizes features, saves the trained parameters to disk, and provides an interactive prediction mode.



## 📌 Overview

This project demonstrates:

* CSV data loading
* Multiple linear regression from scratch
* Feature scaling (mean + standard deviation)
* Gradient descent optimization
* Model saving (`model.txt`)
* Model loading for instant predictions
* Clean terminal UI

It is ideal for learning machine learning fundamentals without external libraries.



## 📁 Project Structure


housing_predictor.cpp   # Main program (training + prediction)
housing_predictor.exe
housing.csv             # Dataset file
model.txt               # Saved model parameters (auto-generated after training)
README.md               # Project documentation




## ✨ Features

* ✔ Load dataset from CSV
* ✔ Automatic feature normalization
* ✔ Gradient Descent with convergence detection
* ✔ Adjustable learning rate & iteration limit
* ✔ Save model to `model.txt`
* ✔ Load model without retraining
* ✔ Interactive prediction mode
* ✔ Clean logging + user-friendly interface



## 🧠 How It Works

The system uses:

### **Algorithm**

* Multiple Linear Regression
* Mean Squared Error (MSE)
* Batch Gradient Descent



## 📊 Dataset Format (`housing.csv`)




## 🔧 Build Instructions

Compile using:


g++ -std=c++17 -O2 housing_predictor.cpp -o housing_predictor.exe




## ▶️ Running the Program

### **1. If training from scratch**


./housing_predictor.exe




## 💾 Model File Format (`model.txt`)

The saved model contains:

```
feature_count
theta0 theta1 theta2 ... thetaN
mean1 mean2 ... meanN
std1 std2 ... stdN
```

This allows correct prediction even after restarting the program.



## 👤 Author

Areeba Khan
