#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
inline void SWAP(int *a, int *b) {
    int c = *b;
    *b = *a;
    *a = c;
}
typedef struct Node{
    int data;
    int red_or_black;
    int tree_size;
    int node_size;
    struct Node *father;
    struct Node *left;
    struct Node *right;
} node;
node *initialize(int input) {
    node *point = (node *)calloc(1, sizeof(node));
    if (point == NULL) {
        printf("No memory\n");
        exit(1);
    }
    point->data = input;
    point->left = NULL;
    point->right = NULL;
    point->red_or_black = 1;
    point->tree_size = 1;
    point->node_size = 1;
    point->father = NULL;
    return point;
}
node *brother(node *this_node) {
    if (this_node == NULL || this_node->father == NULL) {
        printf("error3");
        exit(1);
    }
    if (this_node->father->right == this_node) {
        return this_node->father->left;
    }
    return this_node->father->right;
}

int update(node *present) {
    int TreeSize = present->node_size;
    if (present->left != NULL) {
        TreeSize += present->left->tree_size;
    }
    if (present->right != NULL) {
        TreeSize += present->right->tree_size;
    }
    return TreeSize;
}

void update_from_leaf(node *present) {
    node *iterater = present;
    while (iterater != NULL && iterater->father != NULL) {
        iterater->tree_size = update(iterater);
        iterater = iterater->father;
    }
    iterater->tree_size = update(iterater);
}

void rotate(node *center, node **root) {
    if (center == NULL || center->father == NULL) {
        return;
    }
    node *father_of_center = center->father;
    if (father_of_center->right == center) {
        father_of_center->right = center->left;
        if (center->left != NULL) {
            center->left->father = father_of_center;
        }
        center->left = father_of_center;
    } else {
        father_of_center->left = center->right;
        if (center->right != NULL) {
            center->right->father = father_of_center;
        }
        center->right = father_of_center;
    }
    center->father = father_of_center->father;
    if (father_of_center->father != NULL) {
        node *grandfather_of_center = father_of_center->father;
        if (grandfather_of_center->right == father_of_center) {
            grandfather_of_center->right = center;
        } else {
            grandfather_of_center->left = center;
        }
    } else {
        (*root) = center;
    }
    father_of_center->father = center;
    father_of_center->tree_size = update(father_of_center);
    center->tree_size = update(center);
}

void solve_double_red(node *start, node **root) {
    node *center = start;
    while (center->red_or_black == 1 && center->father->red_or_black == 1) {
        if (center->father->father == NULL) {
            center->father->red_or_black = 0;
            break;
        }
        node *leaf = center;
        if ((center->father->right == center && center->father->father->left == center->father) ||
            (center->father->left == center && center->father->father->right == center->father)) {
            leaf = center->father;
            rotate(center, root);
        }
        node *uncle = brother(leaf->father);
        if (uncle == NULL || uncle->red_or_black == 0) {
            leaf->father->red_or_black = 0;
            leaf->father->father->red_or_black = 1;
            rotate(leaf->father, root);
            break;
        } else {
            uncle->red_or_black = 0;
            leaf->father->red_or_black = 0;
            leaf->father->father->red_or_black = 1;
            center = leaf->father->father;
            if (center->father == NULL) {
                center->red_or_black = 0;
                break;
            }
        }
    }
}

void insert(int input, node *present, node **root) {
    if (present == NULL) {
        (*root) = initialize(input);
        return;
    }
    if (input == (present->data)) {
        present->node_size++;
        update_from_leaf(present);
    } else if (input < present->data) {
        if (present->left == NULL) {
            present->left = initialize(input);
            present->left->father = present;
            update_from_leaf(present);
            if (present->red_or_black == 1) {
                solve_double_red(present->left, root);
            }
        } else {
            insert(input, present->left, root);
        }
    }
    else {
        if (present->right == NULL) {
            present->right = initialize(input);
            present->right->father = present;
            update_from_leaf(present);
            if (present->red_or_black == 1) {
                solve_double_red(present->right, root);
            }
        } else {
            insert(input, present->right, root);
        }
    }
}

void erase_have_one_son(node *present, node **root) {
    node *new_leaf = present;
    if (new_leaf->left != NULL) {
        new_leaf = new_leaf->left;
    } else {
        new_leaf = new_leaf->right;
    }
    if (present->father == NULL) {
        *root = new_leaf;
        new_leaf->father = NULL;
        new_leaf->red_or_black = 0;
    } else {
        if (present->father->left == present) {
            present->father->left = new_leaf;
        } else {
            present->father->right = new_leaf;
        }
        new_leaf->father = present->father;
        new_leaf->red_or_black = 0;
    }
    free(present);
}

void es_double_red_nephew(node *bro, node *fat, node **root) {
    if (bro == fat->right) {
        bro->right->red_or_black = 0;
    } else {
        bro->left->red_or_black = 0;
    }
    bro->red_or_black = fat->red_or_black;
    fat->red_or_black = 0;
    rotate(bro, root);
}

void es_one_red_nephew(node *bro, node *fat, node **root) {
    node *newbro = bro;
    if (newbro == fat->right && (newbro->left != NULL && newbro->left->red_or_black == 1)) {
        newbro->red_or_black = 1;
        newbro->left->red_or_black = 0;
        newbro = newbro->left;
        rotate(newbro, root);
    }
    if (newbro == fat->left && (newbro->right != NULL && newbro->right->red_or_black == 1)) {
        newbro->red_or_black = 1;
        newbro->right->red_or_black = 0;
        newbro = newbro->right;
        rotate(newbro, root);
    }
    if (newbro == fat->right) {
        newbro->right->red_or_black = fat->red_or_black;
    } else {
        newbro->left->red_or_black = fat->red_or_black;
    }
    rotate(newbro, root);
}

void e_solve_black(node *Brother, node **root) {
    node *bro = Brother;
    while (bro->father != NULL) {
        node *fat = bro->father;
        if (bro->red_or_black == 0) {
            if (bro->left != NULL && bro->right != NULL &&
                bro->left->red_or_black == 1 && bro->right->red_or_black == 1) {
                es_double_red_nephew(bro, fat, root);
                break;
            } else if ((bro->left != NULL && bro->left->red_or_black == 1) ||
                    (bro->right != NULL && bro->right->red_or_black == 1)) {
                es_one_red_nephew(bro, fat, root);
                break;
            } else {
                if (fat->red_or_black == 1) {
                    fat->red_or_black = 0;
                    bro->red_or_black = 1;
                    break;
                } else {
                    bro->red_or_black = 1;
                    if (fat->father == NULL) {
                        break;
                    } else {
                        bro = brother(fat);
                    }
                }
            }
        } else {
            node *real_bro = fat;
            if (bro == fat->left) {
                real_bro = bro->right;
            } else {
                real_bro = bro->left;
            }
            fat->red_or_black = 1;
            bro->red_or_black = 0;
            rotate(bro, root);
            bro = real_bro;
        }
    }
}

void erase_have_no_son(node *present, node **root) {
    if (present->father == NULL) {
        *root = NULL;
        free(present);
    } else {
        node *Brother = brother(present);
        if (present->father->left == present) {
            present->father->left = NULL;
        } else {
            present->father->right = NULL;
        }
        if (present->red_or_black == 1) {
            free(present);
        } else {
            free(present);
            e_solve_black(Brother, root);
        }
    }
}

void erase(int inq, node *present, node **root) {
    if (present == NULL) {
        return;
    }
    if (inq < present->data) {
        if (present->left == NULL) {
            return;
        } else {
            erase(inq, present->left, root);
        }
    } else if (inq > present->data) {
        if (present->right == NULL) {
            return;
        } else {
            erase(inq, present->right, root);
        }
    } else {
        if (present->node_size > 1) {
            present->node_size--;
            update_from_leaf(present);
        } else {
            if (present->left != NULL && present->right != NULL) {
                node *iterater = present->right;
                while (iterater->left != NULL) {
                    iterater = iterater->left;
                }
                SWAP(&iterater->data, &present->data);
                SWAP(&iterater->node_size, &present->node_size);
                present = iterater;
            }
            present->node_size--;
            update_from_leaf(present);
            if (present->left != NULL || present->right != NULL) {
                erase_have_one_son(present, root);
            } else {
                erase_have_no_son(present, root);
            }
        }
    }
}

int rank(int input, node *present, int if_consider_end_node) {
    int size_of_left_tree = 0;
    if (present == NULL) {
        printf("error1");
        exit(1);
    }
    if (present->left != NULL) {
        size_of_left_tree = present->left->tree_size;
    }
    if (input < present->data) {
        if (present->left != NULL) {
            return rank(input, present->left, if_consider_end_node);
        }
        return 0;
    }
    if (input > present->data){
        if (present->right != NULL) {
            return rank(input, present->right, if_consider_end_node)
                   + present->node_size
                   + size_of_left_tree;
        }
        return present->node_size + size_of_left_tree;
    }
    if (if_consider_end_node == 0) {
        return size_of_left_tree;
    }
    return size_of_left_tree + present->node_size;
}

int find(int inq, node *present) {
    int size_of_left_tree = 0;
    if (present == NULL) {
        printf("error2");
        exit(1);
    }
    if (inq == 0) {
        return -2147483647;
    }
    if (present->left != NULL) {
        size_of_left_tree = present->left->tree_size;
    }
    if (inq <= size_of_left_tree) {
        return find(inq, present->left);
    }
    if (inq > size_of_left_tree && inq <= size_of_left_tree + present->node_size) {
        return present->data;
    }
    if (present->right != NULL) {
        return find(inq - (size_of_left_tree + present->node_size) , present->right);
    }
    return 2147483647;
}

int upper_bound(node *root, int inq) {
    return find(rank(inq, root, 1) + 1, root);
}

int lower_bound(node *root, int inq) {
    return find(rank(inq, root, 0), root);
}

void deletetree(node **root) {
    if (root == NULL || *root == NULL) {
        return;
    }
    if ((*root)->left != NULL) {
        deletetree(&(*root)->left);
        (*root)->left = NULL;
    }
    if ((*root)->right != NULL) {
        deletetree(&(*root)->right);
        (*root)->right = NULL;
    }
    free(*root);
}

void dfs(node *present) {
    if (present == NULL) {
        return;
    }
    printf("%d node: %d tree: %d ", present->data, present->node_size, present->tree_size);
    if (present->left != NULL) {
        printf("left: %d ", present->left->data);
    }
    if (present->right != NULL) {
        printf("right: %d ", present->right->data);
    }
    printf("\n");
    if (present->left != NULL) {
        dfs(present->left);
    }
    if (present->right != NULL) {
        dfs(present->right);
    }
}
int main() {
    int allq = 0;
    int First = 0;
    int fq = 0;
    scanf("%d", &allq);
    node *root = NULL;
    for (int i = 0; i < allq; i ++) {
        int opt = 0;
        int xxx = 0;
        scanf("%d %d" , &opt , &xxx);
        switch (opt) {
            case 2: {
                erase(xxx, root, &root);
                break;
            }
            case 3: {
                printf("%d\n", rank(xxx, root, 0) + 1);
                break;
            }
            case 4: {
                printf("%d\n", find(xxx, root));
                break;
            }
            case 5: {
                printf("%d\n", lower_bound(root, xxx));
                break;
            }
            case 6: {
                printf("%d\n", upper_bound(root, xxx));
                break;
            }
            default: {
                insert(xxx, root, &root);
            }
        }
        // dfs(root);
    }
    deletetree(&root);
    return 0;
}