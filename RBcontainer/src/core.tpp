template<typename T>
RBContainer<T>::Node::Node(const T& value) : data(value), color(RED) {
}

template<typename T>
RBContainer<T>::RBContainer() : root(nullptr) {
}

template<typename T>
void RBContainer<T>::rotateLeft(std::shared_ptr<Node> node) {
    std::shared_ptr<Node> nodeY = node->right;
    node->right = nodeY->left;
    if (nodeY->left) {
        nodeY->left->parent = node;
    }
    nodeY->parent = node->parent;
    if (!node->parent) {
        root = nodeY;
    } else if (node == node->parent->left) {
        node->parent->left = nodeY;
    } else {
        node->parent->right = nodeY;
    }
    nodeY->left = node;
    node->parent = nodeY;
}

template<typename T>
void RBContainer<T>::rotateRight(std::shared_ptr<Node> node) {
    std::shared_ptr<Node> nodeY = node->left;
    node->left = nodeY->right;
    if (nodeY->right) {
        nodeY->right->parent = node;
    }
    nodeY->parent = node->parent;
    if (!node->parent) {
        root = nodeY;
    } else if (node == node->parent->right) {
        node->parent->right = nodeY;
    } else {
        node->parent->left = nodeY;
    }
    nodeY->right = node;
    node->parent = nodeY;
}

template<typename T>
void RBContainer<T>::fixInsert(std::shared_ptr<Node> node) {
    while (node->parent && node->parent->color == RED) {
        if (node->parent == node->parent->parent->right) {
            std::shared_ptr<Node> nodeUncle = node->parent->parent->left;
            if (nodeUncle && nodeUncle->color == RED) {
                nodeUncle->color = BLACK;
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->left) {
                    node = node->parent;
                    rotateRight(node);
                }
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                rotateLeft(node->parent->parent);
            }
        } else {
            std::shared_ptr<Node> nodeUncle = node->parent->parent->right;
            if (nodeUncle && nodeUncle->color == RED) {
                nodeUncle->color = BLACK;
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->right) {
                    node = node->parent;
                    rotateLeft(node);
                }
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                rotateRight(node->parent->parent);
            }
        }
        if (node == root) break;
    }
    root->color = BLACK;
}


template<typename T>
void RBContainer<T>::insert(const T& data) {
    std::shared_ptr<Node> newNode = std::make_shared<Node>(data);
    std::shared_ptr<Node> nodeParent = nullptr;
    std::shared_ptr<Node> nodeCurrent = root;
    while (nodeCurrent) {
        nodeParent = nodeCurrent;
        if (newNode->data < nodeCurrent->data) {
            nodeCurrent = nodeCurrent->left;
        } else {
            nodeCurrent = nodeCurrent->right;
        }
    }
    newNode->parent = nodeParent;
    if (!nodeParent) {
        root = newNode;
    } else if (newNode->data < nodeParent->data) {
        nodeParent->left = newNode;
    } else {
        nodeParent->right = newNode;
    }
    fixInsert(newNode);
}

template<typename T>
std::shared_ptr<typename RBContainer<T>::Node> RBContainer<T>::minimum(std::shared_ptr<Node> node) {
    while (node->left) {
        node = node->left;
    }
    return node;
}

template<typename T>
void RBContainer<T>::transplant(std::shared_ptr<Node> nodeU, std::shared_ptr<Node> nodeV) {
    if (!nodeU->parent) {
        root = nodeV;
    } else if (nodeU == nodeU->parent->left) {
        nodeU->parent->left = nodeV;
    } else {
        nodeU->parent->right = nodeV;
    }
    
    if (nodeV) {
        nodeV->parent = nodeU->parent;
    }
}

template<typename T>
void RBContainer<T>::fixDelete(std::shared_ptr<Node> node) {
    while (node != root && (!node || node->color == BLACK)) {
        if (!node || !node->parent) break;

        if (node == node->parent->left) {
            std::shared_ptr<Node> nodeBrother = node->parent->right;
            if (!nodeBrother) break;

            if (nodeBrother->color == RED) {
                nodeBrother->color = BLACK;
                node->parent->color = RED;
                rotateLeft(node->parent);
                nodeBrother = node->parent->right;
            }

            if ((!nodeBrother->left || nodeBrother->left->color == BLACK) && 
                (!nodeBrother->right || nodeBrother->right->color == BLACK)) {
                nodeBrother->color = RED;
                node = node->parent;
            } else {

                if (!nodeBrother->right || nodeBrother->right->color == BLACK) {
                    if (nodeBrother->left) nodeBrother->left->color = BLACK;
                    nodeBrother->color = RED;
                    rotateRight(nodeBrother);
                    nodeBrother = node->parent->right;
                }

                nodeBrother->color = node->parent->color;
                node->parent->color = BLACK;
                if (nodeBrother->right) nodeBrother->right->color = BLACK;
                rotateLeft(node->parent);
                node = root;
            }
        } else {
            std::shared_ptr<Node> nodeBrother = node->parent->left;
            if (!nodeBrother) break;

            if (nodeBrother->color == RED) {
                nodeBrother->color = BLACK;
                node->parent->color = RED;
                rotateRight(node->parent);
                nodeBrother = node->parent->left;
            }

            if ((!nodeBrother->right || nodeBrother->right->color == BLACK) && 
                (!nodeBrother->left || nodeBrother->left->color == BLACK)) {
                nodeBrother->color = RED;
                node = node->parent;
            } else {

                if (!nodeBrother->left || nodeBrother->left->color == BLACK) {
                    if (nodeBrother->right) nodeBrother->right->color = BLACK;
                    nodeBrother->color = RED;
                    rotateLeft(nodeBrother);
                    nodeBrother = node->parent->left;
                }

                nodeBrother->color = node->parent->color;
                node->parent->color = BLACK;
                if (nodeBrother->left) nodeBrother->left->color = BLACK;
                rotateRight(node->parent);
                node = root;
            }
        }
    }

    if (node) node->color = BLACK;
}

template<typename T>
bool RBContainer<T>::remove(const T& data) {

    std::shared_ptr<Node> nodeToDelete = root;
    while (nodeToDelete) {
        if (data == nodeToDelete->data) {
            break;
        }
        if (data < nodeToDelete->data) {
            nodeToDelete = nodeToDelete->left;
        } else {
            nodeToDelete = nodeToDelete->right;
        }
    }
    
    if (!nodeToDelete) {
        return false;
    }
    
    std::shared_ptr<Node> nodeY = nodeToDelete;
    std::shared_ptr<Node> nodeX;
    Color yOriginalColor = nodeY->color;

    if (!nodeToDelete->left) {
        nodeX = nodeToDelete->right;
        transplant(nodeToDelete, nodeToDelete->right);
    } 
    else if (!nodeToDelete->right) {
        nodeX = nodeToDelete->left;
        transplant(nodeToDelete, nodeToDelete->left);
    } 
    else {
        nodeY = minimum(nodeToDelete->right);
        yOriginalColor = nodeY->color;
        nodeX = nodeY->right;

        if (nodeY->parent == nodeToDelete) {
            if (nodeX) nodeX->parent = nodeY;
        } else {
            transplant(nodeY, nodeY->right);
            nodeY->right = nodeToDelete->right;
            nodeY->right->parent = nodeY;
        }
        transplant(nodeToDelete, nodeY);
        nodeY->left = nodeToDelete->left;
        nodeY->left->parent = nodeY;
        nodeY->color = nodeToDelete->color;
    }

    if (yOriginalColor == BLACK) {
        if (nodeX) {
            fixDelete(nodeX);
        } else if (root) {
            root->color = BLACK;
        }
    }
    
    return true;
}

template<typename T>
void RBContainer<T>::saveHelper(std::shared_ptr<Node> node, std::ofstream& file) const {
    if (!node) return;
    saveHelper(node->left, file);
    file << node->data << '\n';
    
    saveHelper(node->right, file);
}

template<typename T>
void RBContainer<T>::saveToFile(const char* filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return;
    }
    saveHelper(root, file);
}

template<typename T>
void RBContainer<T>::loadFromFile(const char* filename){
    std::ifstream file(filename);
    if (!file) return;
    T value;
    while(file >> value) {
        insert(value);
    }
    file.close();
}

