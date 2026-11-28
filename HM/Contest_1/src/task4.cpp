#include <iostream>
#include <vector>

class MaxHeap {
private:
    std::vector<int> heap;

    void sift_up(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[i] > heap[parent]) {
                std::swap(heap[i], heap[parent]);
                i = parent;
            } else {
                break;
            }
        }
    }
    void sift_down(int i) {
        int n = heap.size();
        while (2 * i + 1 < n) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int mx = l;

            if (r < n && heap[r] > heap[l]) {
                mx = r;
            }

            if (heap[i] < heap[mx]) {
                std::swap(heap[i], heap[mx]);
                i = mx;
            } else {
                break;
            }
        }
    }

public:
    void push(int val) {
        heap.push_back(val);
        sift_up(heap.size() - 1);
    }

    void pop() {
        if (heap.empty()) return;
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            sift_down(0);
        }
    }

    int top() const {
        return heap[0];
    }

    int size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }
};

class MinHeap {
private:
    std::vector<int> heap;

    void sift_up(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[i] < heap[parent]) {
                std::swap(heap[i], heap[parent]);
                i = parent;
            } else {
                break;
            }
        }
    }

    void sift_down(int i) {
        int n = heap.size();
        while (2 * i + 1 < n) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int mn = l;

            if (r < n && heap[r] < heap[l]) {
                mn = r;
            }

            if (heap[i] > heap[mn]) {
                std::swap(heap[i], heap[mn]);
                i = mn;
            } else {
                break;
            }
        }
    }

public:
    void push(int val) {
        heap.push_back(val);
        sift_up(heap.size() - 1);
    }

    void pop() {
        if (heap.empty()) return;
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            sift_down(0);
        }
    }

    int top() const {
        return heap[0];
    }

    int size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;

    MaxHeap left;
    MinHeap right;

    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        if (left.empty() || x <= left.top()) {
            left.push(x);
        } else {
            right.push(x);
        }
        if (left.size() > right.size() + 1) {
            right.push(left.top());
            left.pop();
        } else if (right.size() > left.size()) {
            left.push(right.top());
            right.pop();
        }
        std::cout << left.top() << '\n';
    }

    return 0;
}