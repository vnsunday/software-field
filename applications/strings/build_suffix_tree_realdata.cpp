#include "tree.hpp"
#include <stack>
#include <string>
#include <vector>
using namespace std;

// According to the definition: 
void find_suffix_links(
        char x,
        string alpha, // Possibly Empty
        std::string nodes[], 
        const int& nnode, 
        std::string edges[][3], 
        const int& nedge) {
    // 
    string str1 = x + alpha;
    // Internal Node 
    return;
}

string path_label(string node,
		string rootnode,
		std::string nodes[],
        const int& nnode,
        std::string edges[][3],
        const int& nedge,
		string& output) {

	stack<string> stpath;
	string pnode; // parent node
	string edge1[3];

	while (node != rootnode) {
		if (parent_node_of(node, nodes, nnode, edges, nedge, pnode, edge1).empty()) {
			stpath.push(edge1[2]);
			node = pnode;
		}
		else {
			return "Invalid node";
		}
	}

	output = "";
	while (!stpath.empty()) {
		output += stpath.top();
		stpath.pop();
	}
	return "";
}

int node_depth() {

}

void build_a_tree() {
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

    // TODO: 
    // Implicit suffix tree 
}

void new_node() {
}

string path1(string& code) {
	return "";
}

int main() {
    build_a_tree();

    string code;
    string ret;

    return 0;
}
