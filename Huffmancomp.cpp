#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>

using namespace std;

// Tree node structure
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char character, int frequency) {
        ch = character;
        freq = frequency;
        left = right = nullptr;
    }
};

// Min-heap comparator
struct compare {
    bool operator()(Node* l, Node* r) {
        return (l->freq > r->freq);
    }
};

// Encode tree recursively
void encodeTree(Node* root, string str, unordered_map<char, string> &huffmanCode) {
    if (root == nullptr) return;

    if (!root->left && !root->right) {
        huffmanCode[root->ch] = str;
    }

    encodeTree(root->left, str + "0", huffmanCode);
    encodeTree(root->right, str + "1", huffmanCode);
}

// Decode tree recursively
string decodeTree(Node* root, string encodedString) {
    string decodedString = "";
    Node* curr = root;
    // size_t prevents sign mismatch warnings against encodedString.size()
    for (size_t i = 0; i < encodedString.size(); i++) {
        if (encodedString[i] == '0') {
            curr = curr->left;
        } else {
            curr = curr->right;
        }

        if (!curr->left && !curr->right) {
            decodedString += curr->ch;
            curr = root; 
        }
    }
    return decodedString;
}

// Recursively free allocated heap memory to prevent memory leaks
void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void buildHuffmanTree(string text) {
    if (text == "") return;

    unordered_map<char, int> freq;
    for (char ch : text) {
        freq[ch]++;
    }

    priority_queue<Node*, vector<Node*>, compare> pq;

    for (auto pair : freq) {
        pq.push(new Node(pair.first, pair.second));
    }

    // EDGE CASE FIX: Handle strings with only 1 distinct character
    if (pq.size() == 1) {
        Node* singleNode = pq.top(); pq.pop();
        Node* dummyRoot = new Node('\0', singleNode->freq);
        dummyRoot->left = singleNode;
        pq.push(dummyRoot);
    }

    while (pq.size() != 1) {
        Node *left = pq.top(); pq.pop();
        Node *right = pq.top(); pq.pop();

        Node *sumNode = new Node('\0', left->freq + right->freq);
        sumNode->left = left;
        sumNode->right = right;
        pq.push(sumNode);
    }

    Node* root = pq.top();

    unordered_map<char, string> huffmanCode;
    encodeTree(root, "", huffmanCode);

    string encodedString = "";
    for (char ch : text) {
        encodedString += huffmanCode[ch];
    }

    string decodedString = decodeTree(root, encodedString);

    int originalBits = text.length() * 8; 
    int compressedBits = encodedString.length(); 
    double spaceReduction = 100.0 - ((double)compressedBits / originalBits * 100.0);

    cout << "--- Huffman Compression Diagnostics ---\n\n";
    cout << "Original Text: " << text << "\n";
    cout << "Encoded Data : " << encodedString << "\n";
    cout << "Decoded Text : " << decodedString << "\n\n";
    
    if (text == decodedString) {
        cout << "[SUCCESS] Data integrity verified.\n\n";
    } else {
        cout << "[FAILED] Data integrity loss detected.\n\n";
    }

    cout << "--- Compression Statistics ---\n";
    cout << "Original Size   : " << originalBits << " bits\n";
    cout << "Compressed Size : " << compressedBits << " bits\n";
    cout << "Space Reduction : " << spaceReduction << "%\n";

    // MEMORY LEAK FIX: Free the tree before the function ends
    freeTree(root);
}

int main() {
    // Standard test
    string text = "lossless text compression lossless text compression";
    buildHuffmanTree(text);
    
    cout << "\n========================================\n\n";

    // Extreme Edge Case Test
    string edgeCaseText = "aaaaabbbbb";
    cout << "Running Edge Case Test:\n";
    buildHuffmanTree(edgeCaseText);

    return 0;
}