#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <array>
#include <vector>
#include <stack>
#include <string>
#include "tree.hpp"

using namespace std;
/*==================================================
    i: phase (i+1)  
    j: extension 
 *==================================================*/
int single_extension( 
    string nodes[],
    int& nnode,
    string edges[][3],
    int& nedge,
    string leaf_i, /* the pointer to the node S[1..i] */
    int i,
    int j) {
            
    /*========================================
        Current Tree (i): nodes, nnode, edges, nedge
        Accumulated State:
            a pointer to the leaf S[1..i]
        
     *========================================*/
     /*========================================
        Unit-Tasks
        UT1. Calculating Path from a Leaf Node []
        UT2. Manage a Suffix Link List 
                
        UT3. Manage a suffix link l
      *========================================*/
    //     
    // Seeking the Edge to the current pointer leaf.
    // Find the full path from root 
    // Tree Travesing 
    // 
    string root = "root";
    string node1 = "root";
    string parent1 = "";
    string edge1[3];
    string arrlabel[50];
    vector<string> vpath;
    array<string,3> v2;
    string path;
    // vector<array<string,2>> vSL; // Suffix Links
    string arSL[100][2]; // 
    int nSL;
    
    // vector<array<string,2>> suffix_link;
    // A. Traversing tree from Root to the Leaf 
    vpath.clear();

    while (true) {

        if (parent_node_of(node1, nodes, nnode, edges, nedge, parent1, edge1).empty()) {
            string lb1 = edge1[2]; // Label of the path
            vpath.push_back(lb1);
            // vpath.push_back()
        }
    }
    path = "";
    for (int i=vpath.size()-1;i>=0;i--) { path += vpath[i]; }

    // B. Traversing the Root
    // Traversing the Root 
    // Traversing the 
    return 0;
}

int walk_down(
    string nodes[],
    int& nnode,
    string edges[][3],
    int& nedge,
    string node) {
    nnode = 0;
    nedge = 0;
    vector<array<string,3>> vedge;
    string wnode; // walking node

    /*============================================================
        Structuring The Many Paths.
     *============================================================*/
    string paths[10000];    // Forward star
    int arrpath[100];
    int arrpath1[100];
    int npath;

    stack<vector<string>> stack;    // stack
    // Multiple Dimensional Array 
    npath = 0;

    // Array? 
    // Stack 
    // While 
    while (children_relation_of(node, nodes, nnode, edges, nedge, vedge).empty()) {
        // Array

        // Array 
    }

    while (!stack.empty()) {
        // 
        vector<string> vpath = stack.top();
        stack.pop();
        string node_e = vpath[vpath.size()-1];

        // IsLeaf?
        // Walking-down-node-e first child
        // 
        if (children_relation_of(node, nodes, nnode, edges, nedge, vedge).empty()) {
        }
    }
    /* Output: Every paths from a root to leaf */
    return 0;
}

int main()
{
    string az01[3] { "a", "b", "c" };
    vector<string> v1;
    return 0;
}