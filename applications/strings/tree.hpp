#ifndef _SOFTWAREFIELD_APPLICATIONS_TREE_HPP_
#define _SOFTWAREFIELD_APPLICATIONS_TREE_HPP_

#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <algorithm>
#include <array>
#include <string>
#include <string.h>
#include <vector>

struct DefaultCopy {
	template <typename T>
	void operator() (T& dst, const T& src) {
		if constexpr (std::is_copy_assignable_v<T>) {
			dst = src;
		}
		else {
			static_assert(!std::is_same_v<T,T>,
					"T is not copy-assignable; pass a custom copy_fn.");
		}
	}
};

struct CompareEdge {
    bool operator()(const std::string val[], const std::string val2[]) const {
    	if ( (val[0] == val2[0])){
    		return (val[1] < val2[1]);
    	}
    	else {
    		return val[0] < val2[0];
    	}
    }
};

inline void initialize_tree(std::string root_node, std::string nodes[], int& nnode, std::string edges[][3], int& nedge) {
    nodes[0] = root_node;
    nnode = 1;
    nedge = 0;
}

inline std::string new_node(std::string node_code, std::string parent_node, std::string edge_label, std::string nodes[], int& nnode, std::string edges[][3], int& nedge) {

    // Already existed
    if (std::binary_search(nodes, nodes + nnode, node_code) || 
        !std::binary_search(nodes, nodes + nnode, parent_node)) {
        // 
        return "Invalid node code";                        
    }

    std::string* pupper;
    // Upperbound:
    // Return value:
    //    The position 
    // Insert 
    pupper = std::upper_bound(nodes, nodes + nnode, node_code);
    std::move_backward(pupper, nodes + nnode, nodes + nnode + 1);
    (*pupper) = node_code;
    nnode++;

    // Adding edges (parent_node => node_code)
    std::string (*pupedg)[3]; // 
    std::string newedge[3] { parent_node, node_code, edge_label };
    
    // pupedg = upper_bound()
    // Move back 
    pupedg = upper_bound(
        edges,
        edges + nedge,
        newedge,
        CompareEdge()
    );
    // Moving backward
    std::string (*it)[3]; // 
    for (it = edges + nedge; it > pupedg; it--) {
        (*it)[0] = (*(it-1))[0];
        (*it)[1] = (*(it-1))[1];
        (*it)[2] = (*(it-1))[2];
    }

    // Assign
    (*pupedg)[0] = newedge[0];
    (*pupedg)[1] = newedge[1];
    (*pupedg)[2] = newedge[2]; 
    nedge++;
    return ""; // Empty : Success
}

inline std::string parent_node_of(std::string node, std::string nodes[], int& nnode, std::string edges[][3], int& nedge, std::string& parent_node) {
    // Find all parent nodes of a specified nodes
    for (int i=0; i<nedge;i++) {
        if (edges[i][1] == node) {
            parent_node = edges[i][0];
            return ""; // Success
        }
    }
    return "Not Found";
}

inline std::string parent_node_of(std::string node, std::string nodes[], const int& nnode, std::string edges[][3], const int& nedge, std::string& parent_node, std::string edge_detail[]) {
    // Find all parent nodes of a specified nodes
    for (int i=0; i<nedge;i++) {
        if (edges[i][1] == node) {
            parent_node = edges[i][0];

            edge_detail[0] = edges[i][0];
            edge_detail[1] = edges[i][1];
            edge_detail[2] = edges[i][2];
            return ""; // Success
        }
    }
    return "Not Found";
}

inline std::string children_nodes_of(std::string node, std::string nodes[], const int& nnode, std::string edges[][3], const int& nedge, std::vector<std::string>& children) {
    children.clear();
    for (int i=0; i<nedge; i++) {
        if (edges[i][1] == node) {
            children.push_back(edges[i][2]);
        }
    }
    return "";
}

inline void print_tree(std::string nodes[], int& nnode, std::string edges[][3], int& nedge) {
	printf("Nodes: ");
	if (nnode > 0) {
		printf("%s", nodes[0].c_str());
	}
	for (int i=0; i<nnode; i++ ) {
		printf(",%s", nodes[i].c_str());
	}
	printf("\r\n");
	for (int i=0; i<nedge;i++) {
		printf("(%s,%s)\r\n", edges[i][0].c_str(), edges[i][1].c_str());
	}
}

// 
// TODO: Find a way to declare vector<string[3]> without declare a wrapper class (overhead)
//      Note: define vector<string[3]> would lead to complier error because; string[3] is not CopyInsertable/MoveInsertable
inline std::string children_relation_of(std::string node, std::string nodes[], const int& nnode, std::string edges[][3], const int& nedge, std::vector<std::array< std::string,3 >>& vchild_edge) {
    vchild_edge.clear();
    for (int i=0; i<nedge; i++) {
        if (edges[i][0] == node) {
            vchild_edge.push_back({ edges[i][0], edges[i][1], edges[i][2] });
        }
    }
    return "";
}

inline std::string get_leaves(std::string nodes[], int& nnode, std::string edges[][3], int& nedge, std::vector<std::string>& vleave) {
    // Spreading 
    std::string root = nodes[0];
    std::string stack[1000];
    std::vector<std::string> vchild;
    int nstack = 0;

    // Tree Travesal
    vleave.clear();
    stack[nstack++] = root;

    while (nstack > 0) {
        std::string node = stack[--nstack];

        children_nodes_of(
            node, 
            nodes, nnode,
            edges, nedge,
            vchild
        );

        if (vchild.size() == 0) {
            vleave.push_back(node);
        }
        else {
            for (int i = 0; i < vchild.size(); i++) {
                stack[nstack++] = vchild[i];
            }
        }
    }
    
    return "";
}

// Tree Version 2
template <typename T>
inline void initialize_tree(std::string root_node, std::string nodes[], int& nnode, std::string edges[][2], T edge_label[], int& nedge) {
    nodes[0] = root_node;
    nnode = 1;
    nedge = 0;
}

template <typename T, typename CopyFnc = DefaultCopy>
inline std::string new_node(std::string node_code, std::string parent_node, T label ,std::string nodes[], int& nnode, std::string edges[][2], T edge_label[], int& nedge, CopyFnc copyfnc = {}) {

	int i, j; // index loop
    // Already existed
    if (std::binary_search(nodes, nodes + nnode, node_code) ||
        !std::binary_search(nodes, nodes + nnode, parent_node)) {
        //
        return "Invalid node code";
    }

    std::string* pupper;
    // Upperbound:
    // Return value:
    //    The position
    // Insert
    pupper = std::upper_bound(nodes, nodes + nnode, node_code);
    std::move_backward(pupper, nodes + nnode, nodes + nnode + 1);
    (*pupper) = node_code;
    nnode++;

    // Adding edges (parent_node => node_code)
    std::string (*pupedg)[2]; //
    std::string newedge[2] { parent_node, node_code };
    // pupedg = upper_bound()
    // Move back
    pupedg = upper_bound(
        edges,
        edges + nedge,
        newedge,
        CompareEdge()
    );
    // Moving backward
    std::string (*it)[2]; //
    for (it = edges + nedge, j = nedge; it > pupedg; it--, j--) {
        (*it)[0] = (*(it-1))[0];
        (*it)[1] = (*(it-1))[1];

        // edge_label[j] = edge_label[j-1];
        copyfnc(edge_label[j-1], edge_label[j]);
    }

    // Assign
    (*pupedg)[0] = newedge[0];
    (*pupedg)[1] = newedge[1];
    int index = pupedg - edges;
    // Temp comment
    // copyfnc(label, edge_label[ index ]);
    return ""; // Empty : Success
}

template <typename T>
void add_ok(T a[]) {

}

#endif
