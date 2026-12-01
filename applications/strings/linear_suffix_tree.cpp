#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <vector>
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
    
    // Seeking the Edge to the current pointer leaf.
    
    // Find the full path from root 
    // Tree Travesing 
    // 
    string root = "root";
    string node1 = "root";
    string parent1 = "";
    string edge1[3];
    while (true) {
        if (parent_node_of(node1, nodes, nnode, edges, nedge, parent1, edge1).empty()) {
            // 
        }
    }

    return 0;
}

int main()
{
    return 0;
}