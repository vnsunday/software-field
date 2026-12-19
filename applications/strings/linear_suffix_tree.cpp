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

string walk_down(
    string nodes[],
    const int& nnode,
    string edges[][3],
    const int& nedge,
    string node,
	vector<vector<string>>& vout) {

	vector<array<string,3>> vedge;
    string wnode; // walking node
    /*============================================================
        Structuring The Many Paths.
     *============================================================*/
    stack<vector<string>> stack;    // stack

    vout.clear();
    stack.push({ node });

    while (!stack.empty()) {
        //
        vector<string> apath = stack.top();
        stack.pop();

        //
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
        	string node_e = apath[apath.size()-1];
        	children_relation_of(node_e, nodes, nnode, edges, nedge, vedge);
        	bLeaf = (vedge.size() == 0);

        	// @Debug
        	printf("node_e = %s. size=%lu\r\n", node_e.c_str(), vedge.size());
        	for (int i =0; i < vedge.size();i++) {
        		printf("children of (%s): %s\r\n", node_e.c_str(), vedge[i][1].c_str());
        	}
        	// @Debug-End

        	// 1st children
        	if (!bLeaf) {
        		// Push non-1st-child paths to stacks
        		for (int i = 1; i < vedge.size(); i++) {
        			vector<string> apath1 = apath;
        			apath1.push_back(vedge[i][1]);

        			stack.push(apath1);
        		}
        		// Append 1st-child to current walking path
        		apath.push_back(vedge[0][1]);
        	}
        	// Reaching a Leaf
        	else {
        		// Yield (record) the walking path
        		vout.push_back(apath);
        	}
        }
        while (!bLeaf);
    }
    /* Output: Every paths from a root to leaf */
    return "";
}

/*============================================================
 * Key-Observation:  1st character comparison each branch
 *     (1) No two edges out of a node can have edge-labels beginning with the same character
 *============================================================*/
string walk_down_suffixtree(
    string nodes[],
    const int& nnode,
    string edges[][3],
    const int& nedge,
	string node,
    string beta,
	vector<string>& vout,
	int& iedge) {

	vector<array<string,3>> vedge;
	string wnode; // walking node
	/*============================================================
		Structuring The Many Paths.
	 *============================================================*/
	stack<vector<string>> stack;    // stack

	vout.clear();
	stack.push({ node });
	int iwb = 0;    // Walking Beta index
	int nbt = beta.length(); // Length of beta
	iedge = -1;
	int i, j;
	int nLE; // Edge-length
	bool bMatched = true;

	vout.clear();


	// Choose Branch
	while ((iwb < nbt) && bMatched) {
		// int m,n
		// Choose Right Branch
		children_relation_of(node, nodes, nnode, edges, nedge, vedge);

		for (i=0; i<vedge.size(); i++) {
			if (vedge[i][2][0] == beta[iwb]) {
				break; // Found
			}
		}

		// Found
		if (i < vedge.size()) {
			iwb++;
			iedge = 1; // root
			nLE = vedge[i][2].length();

			for (; iedge < nLE && iwb < nbt && vedge[i][2][iedge] == beta[iwb]; iedge++, iwb++) {}
			node = vedge[i][1]; // Node
		}
		else {
			bMatched = false;
		}
	}
	/* Output: Every paths from a root to leaf */
	return "";
}

string find_paths_contains_beta(string beta, string nodes[], int& nnode, string edges[][3], int& nedge) {
	// Walk down every tree
	vector<vector<string>> vout;
	if (walk_down(nodes, nnode, edges, nedge, "root", vout).empty()) {
		for (int i=0; i<vout.size();i++) {

		}
	}
	return "";
}

string Ukkonen_bruteforce(string str, string nodes[], int& nnode, string edges[][3], int& nedge) {
	int m = str.length();
	string sfl[100][2]; // Suffix links

	/*========================================================================
	 *
	 * U1. Construct tree I[0]
	 * U2. Phase(i+1) (for 0 < i+1 <= m-1)   [Phase Loop]
	 *     Tree I[i+1]=I[i]
	 *     U2.1. Extension Loop (j=0->i+1)
	 *     			Applies rules for to update tree I[i+1]
	 * Note: String is zero-index
	 *========================================================================*/

	// U1. Construct Tree I[1]
    string rfn; // Reference to Furthest Node
    string rpen; // Reference to Pre-end Node
                    // Meaning: (rpen, rfn) is the furthest edge in current tree
	initialize_tree("root", nodes, nnode, edges, nedge);
	new_node("0", "root", str.substr(0,1), nodes, nnode, edges, nedge);
    
    rfn = "0";
    rpen = "root";

	// Phase Loop
	for (int i=0; i + 1 <=m-1; i++) {
		// Phase (i+1)

        // The 1st extension j=0
		for (int j=0; j<=i+1; j++) {
			// Extension j
			string beta = str.substr(j, i + 1 - j);  // S[j..i]

			//U2.1. Apply rules
			// Rule1.
            // Find the end of Beta in the current tree
			// Walking down all tree paths
			string root = "root";

			// Rule2.

			// Rule3.
            
		}
	}
	return "";
}

string Ukkonen() {
    /*============================================================
     * Suffix Links
     *============================================================*/
    string vsfl[100][2]; // Suffix Links
    int nsfl = 0; // Suffix Link Count
    int i, j; // 

    // Add. A suffix Links
    string v = "root";
    string sv = "leaf1";
    string ar[2] { v, sv };
	string (*it)[2];
    it = std::upper_bound(vsfl, vsfl + nsfl, ar);

    return "";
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
	printf("new_node=%s\r\n", new_node("xa", "root", "", nodes, nnode, edges, nedge).c_str());
	new_node("bxac;1", "xa", "", nodes, nnode, edges, nedge);
	new_node("a", "root", "", nodes, nnode, edges, nedge);
	new_node("bxac;2", "a", "", nodes, nnode, edges, nedge);
	new_node("c;5", "a", "", nodes, nnode, edges, nedge);
	new_node("c;6", "root", "", nodes, nnode, edges, nedge);
	new_node("bxac;3", "root", "", nodes, nnode, edges, nedge);

	print_tree(nodes, nnode, edges, nedge);
	string node_e("root");
	for (int i=0; i < nedge; i++) {
		if (edges[i][0] == node_e) {
			printf("Found (%s,%s)\r\n", edges[i][0].c_str(), edges[i][1].c_str());
		}
	}

	vector<vector<string>> vpath;
	walk_down(nodes, nnode, edges, nedge, "root", vpath);

	for (int i = 0; i <vpath.size(); i++) {
		printf("Path(%02d): ", i);

		if (vpath[i].size()>0) {
			printf("(%s)", vpath[i][0].c_str());
		}

		for (int j=1; j<vpath[i].size();j++) {
			printf(", (%s)", vpath[i][j].c_str());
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
    vector<string> v1 { "x", "y", "z"};
    test_walking_down();
    vector<string> v2 = v1;

    printf("v2.size=%lu; v2[0]=%s\r\n", v2.size(), v2[0].c_str());

    int aa[3];
    int aa2[3][2];
    add_ok<int>( aa );
    add_ok<int[2]> ( aa2 ); //
    return 0;
}
