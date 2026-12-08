
#include <bits/stdc++.h>
using namespace std;

double f(double x, int choice) {
    if (choice == 1) return x * x;
    if (choice == 2) return x * x * x;
    if (choice == 3) return sin(x);
    if (choice == 4) return exp(x);
    if (choice == 5) return x * x * x * x;
    if (choice == 6) return cos(x);
    if (choice == 7) return log(x);
    return sqrt(x);
}

double exactValue(double a, double b, int choice) {
    if (choice == 1) return (pow(b, 3) - pow(a, 3)) / 3.0;
    if (choice == 2) return (pow(b, 4) - pow(a, 4)) / 4.0;
    if (choice == 3) return cos(a) - cos(b);
    if (choice == 4) return exp(b) - exp(a);
    if (choice == 5) return (pow(b, 5) - pow(a, 5)) / 5.0;
    if (choice == 6) return sin(b) - sin(a);
    if (choice == 7) return (b * log(b) - b) - (a * log(a) - a);
    return (2.0 / 3.0) * (pow(b, 1.5) - pow(a, 1.5));
}

double trapezoidal(double a, double b, int n, int choice) {
    double h = (b - a) / n;
    double sum = f(a, choice) + f(b, choice);

    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        sum += 2.0 * f(x, choice);
    }

    return (h / 2.0) * sum;
}

double simpsonOneThird(double a, double b, int n, int choice) {
    double h = (b - a) / n;
    double sum = f(a, choice) + f(b, choice);

    for (int i = 1; i < n; i++) {
        double x = a + i * h;

        if (i % 2 == 0)
            sum += 2.0 * f(x, choice);
        else
            sum += 4.0 * f(x, choice);
    }

    return (h / 3.0) * sum;
}

double simpsonThreeEighth(double a, double b, int n, int choice) {
    double h = (b - a) / n;
    double sum = f(a, choice) + f(b, choice);

    for (int i = 1; i < n; i++) {
        double x = a + i * h;

        if (i % 3 == 0)
            sum += 2.0 * f(x, choice);
        else
            sum += 3.0 * f(x, choice);
    }

    return (3.0 * h / 8.0) * sum;
}

void showError(double approximate, double exact) {
    double absoluteError = abs(approximate - exact);

    cout << "Absolute Error   : " << absoluteError << '\n';

    if (abs(exact) > 1e-12) {
        double relativeError = absoluteError / abs(exact);
        double percentageError = relativeError * 100.0;

        cout << "Relative Error   : " << relativeError << '\n';
        cout << "Percentage Error : " << percentageError << "%\n";
    }
    else {
        cout << "Relative Error   : N/A\n";
        cout << "Percentage Error : N/A\n";
    }
}

int main() {
    cout << fixed << setprecision(6);

    cout << "========================================\n";
    cout << "     NUMERICAL INTEGRATION CALCULATOR\n";
    cout << "========================================\n\n";

    cout << "Select a function:\n";
    cout << "1. f(x) = x^2\n";
    cout << "2. f(x) = x^3\n";
    cout << "3. f(x) = sin(x)\n";
    cout << "4. f(x) = e^x\n";
    cout << "5. f(x) = x^4\n";
    cout << "6. f(x) = cos(x)\n";
    cout << "7. f(x) = ln(x)\n";
    cout << "8. f(x) = sqrt(x)\n";
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;

    if (choice < 1 || choice > 8) {
        cout << "Invalid function choice.\n";
        return 0;
    }

    double a, b;

    cout << "\nEnter lower limit (a): ";
    cin >> a;

    cout << "Enter upper limit (b): ";
    cin >> b;

    if (a >= b) {
        cout << "Invalid limits. The upper limit must be greater than the lower limit.\n";
        return 0;
    }

    if (choice == 7 && a <= 0) {
        cout << "Invalid limits for ln(x). Both limits must be positive.\n";
        return 0;
    }

    if (choice == 8 && a < 0) {
        cout << "Invalid limits for sqrt(x). Limits must be non-negative.\n";
        return 0;
    }

    int n;

    cout << "Enter number of subintervals: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid n. Please enter a positive number.\n";
        return 0;
    }

    double h = (b - a) / n;
    double exact = exactValue(a, b, choice);

    bool valid13 = (n % 2 == 0);
    bool valid38 = (n % 3 == 0);

    cout << "\n----------- FUNCTION VALUE TABLE -----------\n";

    cout << setw(12) << "i"
         << setw(16) << "x"
         << setw(16) << "f(x)" << '\n';

    for (int i = 0; i <= n; i++) {
        double x = a + i * h;

        cout << setw(12) << i
             << setw(16) << x
             << setw(16) << f(x, choice) << '\n';
    }

    double trap = trapezoidal(a, b, n, choice);

    double simp13 = 0, simp38 = 0;

    if (valid13)
        simp13 = simpsonOneThird(a, b, n, choice);

    if (valid38)
        simp38 = simpsonThreeEighth(a, b, n, choice);

    cout << "\n--------------- RESULTS -------------------\n";

    cout << "Step size (h)             : " << h << '\n';
    cout << "Exact integral            : " << exact << '\n';
    cout << "Trapezoidal Rule          : " << trap << '\n';

    cout << "Simpson's 1/3 Rule        : ";
    if (valid13)
        cout << simp13 << '\n';
    else
        cout << "N/A\n";

    cout << "Simpson's 3/8 Rule        : ";
    if (valid38)
        cout << simp38 << '\n';
    else
        cout << "N/A\n";

    cout << "\n--------------- ERROR ANALYSIS -------------\n";

    cout << "\nTrapezoidal Rule:\n";
    showError(trap, exact);

    cout << "\nSimpson's 1/3 Rule:\n";
    if (valid13)
        showError(simp13, exact);
    else
        cout << "N/A\n";

    cout << "\nSimpson's 3/8 Rule:\n";
    if (valid38)
        showError(simp38, exact);
    else
        cout << "N/A\n";

    cout << "\n------------- REFINEMENT ANALYSIS ----------\n";

    cout << setw(10) << "n"
         << setw(18) << "Trapezoidal"
         << setw(18) << "Simpson 1/3"
         << setw(18) << "Simpson 3/8" << '\n';

    int values[] = {2, 3, 4, 5, 6};

    for (int i = 0; i < 5; i++) {
        int currentN = values[i];

        cout << setw(10) << currentN;

        cout << setw(18)
             << trapezoidal(a, b, currentN, choice);

        if (currentN % 2 == 0) {
            cout << setw(18)
                 << simpsonOneThird(a, b, currentN, choice);
        }
        else {
            cout << setw(18) << "N/A";
        }

        if (currentN % 3 == 0) {
            cout << setw(18)
                 << simpsonThreeEighth(a, b, currentN, choice);
        }
        else {
            cout << setw(18) << "N/A";
        }

        cout << '\n';
    }

}

