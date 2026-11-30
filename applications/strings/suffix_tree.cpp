#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <algorithm>
#include <string>
#include <string.h>
#include <vector>

using namespace std;

string nodes[1000]; 
string edges[1000][3]; // Node1,Node2,Label
string tree_edge[1000][3];
int nnode;
int nedge;

struct CompareEdge {
    bool operator()(const string val[3], const string val2[3]) const {
        return val[0] < val2[0];
    }
};
// Tree API 
void initialize_tree(string root_node, string nodes[], int& nnode, string edges[][3], int& nedge) {
    nodes[0] = root_node;
    nnode = 1;
    nedge = 0;
}

string new_node(string node_code, string parent_node, string nodes[], int& nnode, string edges[][3], int& nedge) {
    // int* ptr = std::upper_bound(edge_l, edge_l + 10, nR);
    // int* ptr1 = NULL;
    // std::upper_bound()

    // Already existed
    if (binary_search(nodes, nodes + nnode, node_code) || 
        !binary_search(nodes, nodes + nnode, parent_node)) {
        // 
        return "Invalid node code";                        
    }

    string* pupper;
    // Upperbound:
    // Return value:
    //    The position 

    // Insert 
    pupper = upper_bound(nodes, nodes + nnode, node_code);
    std::move_backward(pupper, nodes + nnode, nodes + nnode + 1);
    (*pupper) = node_code;
    nnode++;

    // Adding edges (parent_node => node_code)
    string (*pupedg)[3]; // 
    string newedge[3] { parent_node, node_code, "" };
    // pupedg = upper_bound()
    // Move back 
    pupedg = upper_bound(
        edges,
        edges + nedge,
        newedge,
        CompareEdge()
    );
    // Moving backward
    string (*it)[3]; // 
    for (it = edges + nedge; it > pupedg; it--) {
        (*it)[0] = (*(it-1))[0];
        (*it)[1] = (*(it-1))[1];
        (*it)[2] = (*(it-1))[2];
    }

    // Assign
    (*pupedg)[0] = newedge[0];
    (*pupedg)[1] = newedge[1];
    (*pupedg)[2] = newedge[2]; 

    return ""; // Empty : Success
}

string parent_node_of(string node, string nodes[], int& nnode, string edges[][3], int& nedge, string& parent_node, string edge_detail[]) {
    // Find all parent nodes of a specified nodes
    
    for (int i=0; i<nedge;i++) {
        if (edges[i][2] == node) {
            parent_node = edges[i][1];

            edge_detail[0] = edges[i][0];
            edge_detail[1] = edges[i][1];
            edge_detail[2] = edges[i][2];
            return ""; // Success
        }
    }
    return "Not Found";
}

string children_nodes_of(string node, string nodes[], int& nnode, string edges[][3], int& nedge, vector<string>& children) {
    children.clear();
    for (int i=0; i<nedge; i++) {
        if (edges[i][1] == node) {
            children.push_back(edges[i][2]);
        }
    }
    return "";
}

string children_relation_of(string node, string nodes[], int& nnode, string edges[][3], int& nedge, vector<string[3]>& vchild_edge) {
    vchild_edge.clear();
    for (int i=0; i<nedge; i++) {
        if (edges[i][1] == node) {
            // string edge1[3] { edges[i][0], edges[i][1], edges[i][2] };
            vchild_edge.push_back({ edges[i][0], edges[i][1], edges[i][2] });
        }
    }
    return "";
}

string path_label(string leaf_node, string nodes[], int nnode, string edges[][3], int nedge) {
    // Find path label 
    // Spread wider
    int index = atoi(leaf_node.c_str());
    bool bRootReached = false;

    string parentnode;
    string endnode = leaf_node;
    string parent_node;
    vector<string> path;
    string edgedata[3];

    path.push_back(leaf_node);
    endnode = leaf_node;

    while (parent_node_of(endnode, 
                        nodes, nnode,
                        edges, nedge, 
                        parent_node,
                        edgedata
                    ).empty()) {
        // path.push_back();
        if (endnode == "root") {
            bRootReached = true;
            break;
        }
    }

    return "";
}

string ukkonen(string str1) {
    int m = str1.length();
    // Construct I[1] - Tree 1. 
    //    Only one Edge (Root,1) L
    int n;
    // 
    nnode = 2;
    nedge = 1;
    nodes[0] = "root";
    nodes[1] = "1"; // Leaf 1
    edges[0][0] = "root";
    edges[0][1] = "1";
    edges[0][2] = str1[0];

    // Phases 
    for (int i=0; i<m-1; i++) {
        // Phase (i+1)
        
        for (int j = 0; j < i+1; j++) {
            // extension j
            // 
            string label_find = str1.substr(j, (i-j+1));
            // TODO: find the label here
        }
    }
    return ""; // Success
}

string find_path(string pathvalue, 
                    string nodes[], 
                    const int &nnode, 
                    string edges[][3], 
                    const int &nedge,
                    vector<vector<string>>& vpath
                ) 
{
    // Find every path
    /*============================================================
     * 
     *============================================================*/
    vpath.clear();
    string root = nodes[0];
    
    // Spreading 
    std::string stack[1000];
    std::string stack_plb[1000]; // Path-Label stack
    std::vector<std::string> vchild;
    std::vector<std::string[3]> vedge_child;
    int nstack = 0;

    // Tree Travesal
    vleave.clear();
    stack_plb[nstack] = "";
    stack[nstack++] = root;

    while (nstack > 0) {
        std::string node = stack[--nstack];
        std::string pathlabel = stack_plb[nstack]; // Accumulated path label 

        children_relation_of(
            node, 
            nodes, nnode,
            edges, nedge,
            vedge_child
        );

        if (vedge_child.size() == 0) {
            vleave.push_back(node);
        }
        else {
            for (int i = 0; i < vedge_child.size(); i++) {
                string pathlb2 = pathlabel + vedge_child[2]; // Accumulate Path Label
                stack[nstack++] = vedge_child[1]; // Children node
            }
        }
    }

    return "";
}

string suffix_extension(string str1, int j, int i) {
    // [j..i] a suffix of [1..i]
    string beta = str1.substr(j, i - j  + 1);

    // Case 1.
    /*==================================================
        R1. beta ends at a leaf.
            beta = S[j..i]
     *==================================================*/


    return "";
}
void build_suffix_link() {
    string s1 = "a";
    string s2 = "ab";

    int n1 = 0;
    int n2 = 10;

    int nEdgeSuffix = 0;
    int arr[100][2];
    arr[nEdgeSuffix][0] = n2; // Path (n2,n1)
    arr[nEdgeSuffix][1] = n1; 
}

void observation_1() {
    // 611
    int jp; // phase index
    int je; // Extension index
    char szBuff[100];
    string path_label_n1("ba");
    string path_label_2("a");

    sprintf(szBuff, "extension %d; phase %d", je, jp);
    //string progress_position(szBuff);
    sprintf(szBuff, "extension %d; phase %d", je + 1, jp + 1);
    //string progress_position(szBuff);
}

int single_suffix_extension() 
{
    
    return 0;
}

int main()
{
    string str1("xabxa");
    initialize_tree("<root>", nodes, nnode, edges, nedge);


    nnode = 0;
    return 0;
}
