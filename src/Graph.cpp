#include "Graph.h"
#include "Queue.h"   // IntQueue for BFS
#include "Stack.h"   // IntStack for DFS (optional)

//Contracts are in Graph.h.

Graph::Graph(int maxNodes)
    : nodes_(nullptr),
      adj_(nullptr),
      capacity_(maxNodes < 0 ? 0 : maxNodes),
      nodeCount_(0),
      edgeCount_(0) {
    if (capacity_ > 0) {
        nodes_ = new Student*[capacity_];
        adj_ = new AdjNode*[capacity_];
        for (int i = 0; i < capacity_; ++i) {
            nodes_[i] = nullptr;
            adj_[i] = nullptr;
        }
    }
}

Graph::~Graph() {
    for (int i = 0; i < capacity_; ++i) {
        AdjNode* curr = adj_[i];
        while (curr != nullptr) {
            AdjNode* next = curr->next;
            delete curr;
            curr = next;
        }
    }
    delete[] adj_;
    delete[] nodes_;
}

bool Graph::addNode(Student* s) {
    if (s == nullptr) {
        return false;
    }
    if (nodeCount_ >= capacity_) {
        return false;
    }
    if (indexOf(s->id) != -1) {
        return false;
    }

    nodes_[nodeCount_] = s;
    adj_[nodeCount_] = nullptr;
    ++nodeCount_;
    return true;
}

bool Graph::addEdge(int idA, int idB) {
    if (idA == idB) {
        return false;
    }

    int idxA = indexOf(idA);
    int idxB = indexOf(idB);
    if (idxA == -1 || idxB == -1) {
        return false;
    }

    AdjNode* curr = adj_[idxA];
    while (curr != nullptr) {
        if (curr->to == idxB) {
            return false;
        }
        curr = curr->next;
    }

    adj_[idxA] = new AdjNode{idxB, adj_[idxA]};
    adj_[idxB] = new AdjNode{idxA, adj_[idxB]};
    ++edgeCount_;
    return true;
}

bool Graph::hasEdge(int idA, int idB) const {
    int idxA = indexOf(idA);
    int idxB = indexOf(idB);
    if (idxA == -1 || idxB == -1) {
        return false;
    }

    AdjNode* curr = adj_[idxA];
    while (curr != nullptr) {
        if (curr->to == idxB) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

int Graph::nodeCount() const {
    return nodeCount_;
}

int Graph::edgeCount() const {
    return edgeCount_;
}

int Graph::neighborCount(int id) const {
    int idx = indexOf(id);
    if (idx == -1) {
        return -1;
    }

    int deg = 0;
    AdjNode* curr = adj_[idx];
    while (curr != nullptr) {
        ++deg;
        curr = curr->next;
    }
    return deg;
}

int* Graph::bfs(int startId, int& count) const {
    count = 0;
    int startIdx = indexOf(startId);
    if (startIdx == -1 || nodeCount_ <= 0) {
        return nullptr;
    }

    bool* visited = new bool[nodeCount_];
    int* queue = new int[nodeCount_];
    int* result = new int[nodeCount_];
    for (int i = 0; i < nodeCount_; ++i) {
        visited[i] = false;
    }

    int front = 0;
    int back = 0;

    visited[startIdx] = true;
    queue[back++] = startIdx;

    while (front < back) {
        int u = queue[front++];
        result[count++] = nodes_[u]->id;

        AdjNode* curr = adj_[u];
        while (curr != nullptr) {
            int v = curr->to;
            if (!visited[v]) {
                visited[v] = true;
                queue[back++] = v;
            }
            curr = curr->next;
        }
    }

    delete[] visited;
    delete[] queue;
    return result;
}

int* Graph::dfs(int startId, int& count) const {
    count = 0;
    int startIdx = indexOf(startId);
    if (startIdx == -1 || nodeCount_ <= 0) {
        return nullptr;
    }

    bool* visited = new bool[nodeCount_];
    int* stack = new int[nodeCount_];
    AdjNode** nextEdge = new AdjNode*[nodeCount_];
    int* result = new int[nodeCount_];
    for (int i = 0; i < nodeCount_; ++i) {
        visited[i] = false;
        nextEdge[i] = adj_[i];
    }

    int top = 0;
    visited[startIdx] = true;
    result[count++] = nodes_[startIdx]->id;
    stack[top++] = startIdx;

    while (top > 0) {
        int u = stack[top - 1];
        AdjNode* curr = nextEdge[u];
        while (curr != nullptr && visited[curr->to]) {
            curr = curr->next;
        }

        if (curr == nullptr) {
            nextEdge[u] = nullptr;
            --top;
        } else {
            nextEdge[u] = curr->next;
            int v = curr->to;
            visited[v] = true;
            result[count++] = nodes_[v]->id;
            stack[top++] = v;
        }
    }

    delete[] visited;
    delete[] stack;
    delete[] nextEdge;
    return result;
}

int Graph::indexOf(int id) const {
    for (int i = 0; i < nodeCount_; ++i) {
        if (nodes_[i] != nullptr && nodes_[i]->id == id) {
            return i;
        }
    }
    return -1;
}