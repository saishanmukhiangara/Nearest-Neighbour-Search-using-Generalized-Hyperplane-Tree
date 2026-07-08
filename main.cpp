#include <bits/stdc++.h>
using namespace std;

struct GHNode {
    vector<double> pivotA, pivotB;
    vector<vector<double>> leafPoints;
    unique_ptr<GHNode> left, right;
    bool isLeaf = false;
};

double euclideanDistance(const vector<double>& a, const vector<double>& b) {
    double sum = 0.0;
    for (size_t i = 0; i < a.size(); i++)
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    return sqrt(sum);
}

void printPoint(const vector<double>& point) {
    cout << "(";
    for (size_t i = 0; i < point.size(); i++) {
        cout << point[i];
        if (i + 1 != point.size()) cout << ", ";
    }
    cout << ")";
}

vector<double> readPoint(int dimension) {
    vector<double> point(dimension);
    for (int i = 0; i < dimension; i++)
        cin >> point[i];
    return point;
}

unique_ptr<GHNode> buildTree(const vector<vector<double>>& points, int leafSize = 1) {
    if (points.empty()) return nullptr;

    auto node = make_unique<GHNode>();

    if ((int)points.size() <= leafSize) {
        node->leafPoints = points;
        node->isLeaf = true;
        return node;
    }

    node->pivotA = points.front();

    int index = 1;
    while (index < (int)points.size() && points[index] == node->pivotA)
        index++;

    if (index == (int)points.size()) {
        node->leafPoints = points;
        node->isLeaf = true;
        return node;
    }

    node->pivotB = points[index];

    vector<vector<double>> leftPoints, rightPoints;

    for (const auto &currentPoint : points) {
        double distanceToA = euclideanDistance(currentPoint, node->pivotA);
        double distanceToB = euclideanDistance(currentPoint, node->pivotB);

        if (distanceToA < distanceToB)
            leftPoints.push_back(currentPoint);
        else
            rightPoints.push_back(currentPoint);
    }

    if (leftPoints.empty() || rightPoints.empty()) {
        node->leafPoints = points;
        node->isLeaf = true;
        return node;
    }

    node->left = buildTree(leftPoints, leafSize);
    node->right = buildTree(rightPoints, leafSize);

    return node;
}

void nearestSearch(GHNode* node,
                   const vector<double>& query,
                   vector<double>& nearestPoint,
                   double& minimumDistance) {

    if (!node) return;

    if (node->isLeaf) {
        for (const auto &currentPoint : node->leafPoints) {
            double distance = euclideanDistance(query, currentPoint);
            if (distance < minimumDistance) {
                minimumDistance = distance;
                nearestPoint = currentPoint;
            }
        }
        return;
    }

    double distanceToA = euclideanDistance(query, node->pivotA);
    double distanceToB = euclideanDistance(query, node->pivotB);

    GHNode* firstChild;
    GHNode* secondChild;

    if (distanceToA < distanceToB) {
        firstChild = node->left.get();
        secondChild = node->right.get();
    } else {
        firstChild = node->right.get();
        secondChild = node->left.get();
    }

    nearestSearch(firstChild, query, nearestPoint, minimumDistance);

    double margin = fabs(distanceToA - distanceToB);

    if (0.5 * margin < minimumDistance)
        nearestSearch(secondChild, query, nearestPoint, minimumDistance);
}

int main() {

    cout << "========== Generalized Hyperplane Tree ==========\n\n";

    int numberOfPoints, dimension;

    cout << "Enter number of points: ";
    cin >> numberOfPoints;

    cout << "Enter dimension: ";
    cin >> dimension;

    if (numberOfPoints <= 0 || dimension <= 0) {
        cout << "\nInvalid input.\n";
        return 0;
    }

    vector<vector<double>> dataset(numberOfPoints);

    cout << "\nEnter the coordinates:\n";

    for (int i = 0; i < numberOfPoints; i++) {
        cout << "Point " << i + 1 << ": ";
        dataset[i] = readPoint(dimension);
    }

    cout << "\nBuilding Generalized Hyperplane Tree...\n";

    auto tree = buildTree(dataset);

    cout << "Tree built successfully.\n";
    cout << "Points Loaded : " << numberOfPoints << "\n";
    cout << "Dimension     : " << dimension << "\n";

    char choice = 'Y';

    while (choice == 'Y' || choice == 'y') {

        cout << "\nEnter query point: ";

        vector<double> query = readPoint(dimension);

        vector<double> nearestPoint;
        double minimumDistance = numeric_limits<double>::max();

        nearestSearch(tree.get(), query, nearestPoint, minimumDistance);

        cout << "\n----------- Search Result -----------\n";
        cout << "Nearest Point : ";
        printPoint(nearestPoint);
        cout << "\nDistance      : " << fixed << setprecision(4)
             << minimumDistance << "\n";
        cout << "-------------------------------------\n";

        cout << "\nSearch another point? (Y/N): ";
        cin >> choice;
    }

    cout << "\nThank you for using the program.\n";

    return 0;
}
