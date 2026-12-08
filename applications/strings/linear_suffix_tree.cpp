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
    string node,
	vector<vector<string>>& vout) {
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
    vout.clear();
    stack.push({ node });

    while (!stack.empty()) {
        // 
        vector<string> apath = stack.top();
        stack.pop();
        string node_e = apath[apath.size()-1];

        // IsLeaf?
        // Walking-down-node-e first child
        // 
        bool bLeaf = false; // Leaf reached?

        /*============================================================
         * Walk-1stchild-Till-Leaf
         *     (W1C_01) From path walk every 1st child path till reaching a leaf
         *     (W2C_02) Add every non-1st-child-path to stack (for scanning later)
         *============================================================*/
        do {
        	children_relation_of(node_e, nodes, nnode, edges, nedge, vedge);
        	bLeaf = vedge.size() == 0;

        	// 1st children
        	if (!bLeaf) {
        		// Push non-1st-child paths to stacks
        		for (int i = 1; i < vedge.size(); i++) {
        			vector<string> apath1 = apath;
        			apath1.push_back(vedge[i][1]);

        			stack.push(apath1);
        		}
        		apath.push_back(vedge[0][1]);
        	}
        	else {
        		// Yield a result
        		vout.push_back(apath);
        	}
        }
        while (!bLeaf);
    }
    /* Output: Every paths from a root to leaf */
    return 0;
}

void test_walking_down() {
	string nodes[1000];
	string edges[1000][3];
	int nnode;
	int nedge;

	string str1 = "xabxac";
	//
	// TODO:
	//        A proper way naming the Middle Leaf node
	//
	initialize_tree("root", nodes, nnode, edges, nedge);
	new_node("xa", "root", "", nodes, nnode, edges, nedge);
	new_node("bxac;1", "xa", "", nodes, nnode, edges, nedge);
	new_node("a", "root", "", nodes, nnode, edges, nedge);
	new_node("bxac;2", "a", "", nodes, nnode, edges, nedge);
	new_node("c;5", "a", "", nodes, nnode, edges, nedge);
	new_node("c;6", "root", "", nodes, nnode, edges, nedge);
	new_node("bxac;3", "root", "", nodes, nnode, edges, nedge);

	vector<vector<string>> vpath;
	walk_down(nodes, nnode, edges, nedge, "root", vpath);

	for (int i = 0; i <vpath.size(); i++) {
		printf("Path(%02d): ", i);

		if (vpath[i].size()>0) {
			printf("%s", vpath[i][0].c_str());
		}

		for (int j=0; j<vpath[i].size();j++) {
			printf(", %s", vpath[i][j].c_str());
		}
		printf("\r\n");
	}
}

void init_indices_tree() {
	string nodes[1000];
	string edges[1000][2];
	int		edgelb[1000][2];
	int nnode;
	int nedge;

	int aa[2] {1, 2};

	auto copyfunc = [](int (&d)[2], const int (&s)[2]) {
        std::copy(std::begin(s), std::end(s), std::begin(d));
    };

	initialize_tree("root", nodes, nnode, edges, edgelb, nedge);
    new_node<int[2]>("n1", "node", aa, nodes, nnode, edges, edgelb, nedge, copyfunc);
}

int main()
{
    string az01[3] { "a", "b", "c" };
    vector<string> v1;
    test_walking_down();

    int aa[3];
    int aa2[3][2];
    add_ok<int>( aa );
    add_ok<int[2]> ( aa2 ); //
    return 0;
}
