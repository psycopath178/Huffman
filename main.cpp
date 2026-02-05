#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#define MAX 5
using namespace std;
struct Data
{
    char name;
    int input;
};
struct TreeNode
{
    Data Rec;
    TreeNode *prev;
    TreeNode *next;
    TreeNode *left;
    TreeNode *right;
    TreeNode(Data details) : Rec(details), prev(NULL), next(NULL), left(NULL), right(NULL) {}
};
class Huffman
{
private:
    TreeNode *head;
    TreeNode *tail;
public:
    Huffman() : head(NULL), tail(NULL) {}
    int menu();
    string inttobits(int num);
    int bitstoint(const string &bits);
    void compress(string name);
    void decompress();//Data tree
    int readFrequency(char name, string read);
    char iterateofString(char name, string ite);
    int computerAllFrequency();
    void sortPriorityQueue(TreeNode *tree);
    string pre_Order(TreeNode *num, char base, string bit);//, char base, string bit
    TreeNode* dequeuehead();
    string openFile();
    void saveFile(string bit, string text, string name);
    string PracOpenTree();
    void Treepre_OrderPrac(TreeNode *num);
    string bit_decompress(TreeNode *num, string bit);
};
int main()
{
    Huffman start;
    while(true)
    {
        system("cls");
        switch(start.menu())
        {
            case 1:
                start.compress(start.openFile());
                system("pause");
                break;
            case 2:
                start.decompress();
                system("pause");
                break;
            case 3:
                system("pause");
                break;
            default:
                break;
        }
    }
    return 0;
}
void Huffman::compress(string name)
{
    head = tail = NULL;
    TreeNode *left, *right, *newNode, *mergedNode;
    Data comp, merged;
    string results = "";
    for(int i =0; i<name.length(); i++)
    {
        char add = iterateofString(name[i], results);
        if(add != '\0')
            results += add;
    }
    for(int j = 0; j<results.length(); j++)
    {
        comp.name = results[j];
        comp.input = readFrequency(results[j], name);
        cout<<"Char: "<<results[j]<<" Frequency: "<<comp.input<<endl;
        newNode = new TreeNode(comp);
        sortPriorityQueue(newNode);
    }
    cout<<"----------------------SORT"<<endl;
    while (head != tail)
    {
        left = dequeuehead();
        right = dequeuehead();
        merged.name = '\0';
        merged.input = left->Rec.input + right->Rec.input;
        mergedNode = new TreeNode(merged);
        mergedNode->left = left;
        mergedNode->right = right;
        sortPriorityQueue(mergedNode);
    }
    string bit = "";
    for(int l =0; l<name.length(); l++)
    {
        bit+=pre_Order(head, name[l],"");
    }
    cout<<"BIT NUMBER: "<<bit<<endl;
    string trial = bit_decompress(head, bit);
    cout<<"Trial: "<<trial<<endl;
    saveFile(bit, results, name);
}
char Huffman::iterateofString(char name, string ite)
{
    for(int i = 0; i<ite.length(); i++)
    {
        if(name == ite[i])
            return '\0';
    }
    return name;
}
int Huffman::readFrequency(char name, string read)
{
    int counter = 0;
    for(int i = 0; i<read.length(); i++)
    {
        if(name == read[i])
            counter++;
    }
    return counter;
}
void Huffman::sortPriorityQueue(TreeNode *tree)
{
    TreeNode *p;
    p = head;
    if (head == NULL)
        head = tail = tree;
    else
    {
        while(p != NULL && p->Rec.input <= tree->Rec.input)
        {
            p = p->next;
        }
        if(p == NULL)
        {
            tail->next = tree;
            tree->prev = tail;
            tail = tree;
        }
        else if(p == head)
        {
            tree->next = head;
            head->prev = tree;
            head = tree;
        }
        else
        {
            tree->next = p;
            tree->prev = p->prev;
            p->prev->next = tree;
            p->prev = tree;
        }
    }
}
string Huffman::pre_Order(TreeNode *num, char base, string bit)
{
    if(num == NULL)
        return "";
    if(num->Rec.name == base)
        return bit;
    string left = pre_Order(num->left, base, bit + "0");
    if (!left.empty())
        return left;
    string right = pre_Order(num->right, base, bit + "1");
    if (!right.empty())
        return right;
    return "";
}
TreeNode* Huffman::dequeuehead()
{
    TreeNode *temp = head;
    if (head == NULL)
    {
         cout << "List is empty." << endl;
         return 0;
    }
    if (temp == head && temp == tail)
        head = tail = NULL;
    else
        head = head->next;
    temp->prev = NULL;
    temp->next = NULL;
    return temp;
}
void Huffman::decompress()//Data tree
{
    ofstream saving("C:\\Users\\Lester Estareja\\Downloads\\output.txt", ios::binary);
    string many = PracOpenTree();
    string bitstostring = "";
    Data merged;
    TreeNode *mergedNode, *left, *right;
    for(int i = many.length() - 1; i >= 0; i--)
    {
        if(many[i] == '1')
        {
            many.pop_back();
            break;
        }
        else
            many.pop_back();
    }
    cout<<many<<endl;
    bitstostring = bit_decompress(head, many);
    cout<<"ANSWER: "<<bitstostring<<endl;
    saving<<bitstostring;
    Treepre_OrderPrac(head);
}
string Huffman::PracOpenTree()
{
    ifstream readTree("C:\\Users\\Lester Estareja\\Downloads\\practicehuffman.txt", ios::binary);
    if (!readTree) {
        cout << "FILE ERROR\n";
        return "";
    }

    head = tail = NULL;
    string token;
    int freq;
    bool readingData = false;
    while (readTree >> token)
    {
        if (token == "DATA:")
        {
            readingData = true;
            string dummy;
            getline(readTree, dummy);
            break;
        }
        readTree>>freq;
        char shifted;
        if(token == "space")
            shifted = ' ';
        else if(token == "newline")
            shifted ='\n';
        else
            shifted = token[0];
        cout<<"char: "<<((unsigned char) (shifted))<<" value: "
            << freq<<endl;
        Data d;
        d.name = shifted;
        d.input = freq;
        TreeNode* node = new TreeNode(d);
        sortPriorityQueue(node);
    }
    string bits = "";
    char c;
    while(readTree.get(c))
    {
        bits += inttobits(int((unsigned char) c ));
    }
    while (head != tail)
    {
        TreeNode* left = dequeuehead();
        TreeNode* right = dequeuehead();
        Data merged;
        merged.name = '\0';
        merged.input = left->Rec.input + right->Rec.input;
        TreeNode* mergedNode = new TreeNode(merged);
        mergedNode->left = left;
        mergedNode->right = right;
        sortPriorityQueue(mergedNode);
    }
    return bits;
}
string Huffman::bit_decompress(TreeNode *num, string bit)
{
    string answer = "";
    TreeNode *traverse = num;
    for(int i = 0; i < bit.size(); i++)
    {
        if(bit[i] == '0')
            traverse = traverse->left;
        else
            traverse = traverse->right;
        if(traverse->left == NULL && traverse->right == NULL)
        {
            answer+=traverse->Rec.name;
            traverse = num;
        }
    }
    return answer;
}
void Huffman::Treepre_OrderPrac(TreeNode *num)
{
    if(num == NULL)
        return;
    cout<<"Tree: "<<num->Rec.name<<" "<<num->Rec.input<<endl;
    Treepre_OrderPrac(num->left);
    Treepre_OrderPrac(num->right);
}
int Huffman::bitstoint(const string &bits)
{
    int value = 0;
    for(int i = 0; i<bits.length(); i++)
    {
        value = value << 1;
        if(bits[i] == '1')
            value = value | 1;
    }
    return value;
}
string Huffman::inttobits(int num)
{
    string bits = "";
    for(int i = 7; i >= 0; i--)
    {
        bits += ((num >> i) & 1) ? '1' : '0';
    }
    return bits;
}
int Huffman::menu()
{
    int choose = 0;
    cout<<"1. Compress File"<<endl;
    cout<<"2. Decompress File"<<endl;
    cout<<"3. Display File"<<endl;
    cout<<"Enter your choice:\t";
    cin>>choose;
    return choose;
}
string Huffman::openFile()
{
    ifstream read("C:\\Users\\Lester Estareja\\Downloads\\ReadFrequency.txt");
    if(!read)
    {
        cout<<"FILE ERROR"<<endl;
        return "";
    }
    string huffman;
    char c;
    while(read.get(c))
    {
        huffman += c;
    }
    cout<<"read: "<<huffman<<endl;
    read.close();
    return huffman;
}
void Huffman::saveFile(string bit, string text, string name)
{
    ofstream saving
    ("C:\\Users\\Lester Estareja\\Downloads\\practicehuffman.txt", ios::binary);
    if(!saving)
    {
        cout<<"FILE ERROR"<<endl;
        return;
    }
    Data comp;
    for(int j = 0; j<text.length(); j++)
    {
        comp.name = text[j];
        comp.input = readFrequency(text[j], name);
        cout<<"Char: "<<text[j]<<" Frequency: "<<comp.input<<endl;
        if(comp.name == ' ')
            saving<<"space"<<" "<<comp.input<<endl;
        else if(comp.name == '\n')
            saving<<"newline"<<" "<<comp.input<<endl;
        else
            saving<<((unsigned char)(comp.name))<<" "<<comp.input<<endl;
    }
    saving<<"DATA:"<<endl;
    int counter = 0;
    string convert="";
    int file = 0;
    for(int m =0; m<bit.length(); m++)
    {
        //cout<<counter;
        convert+= bit[m];
        if(convert.length()== 8)
        {
            file = bitstoint(convert);
            saving<<((unsigned char)file);
            cout<<"8 bits:\t"<<convert<<endl;
            cout<<file<<endl;
            cout<<"Converted to char:\t"<<((unsigned char)file)<<endl;
            convert="";
            counter+=1;
        }
    }
    int pad = 0;
    if(counter != 0)
    {
        for(int b = bit.length() % 8; b < 8; b++)
        {
            if(pad == 0)
                convert+="1";
            else
                convert+="0";
            pad++;
        }
        file = bitstoint(convert);
        saving<<((unsigned char)file);
        cout<<"8 bits:\t"<<convert<<endl;
        cout<<file<<endl;
        cout<<"Converted to char:\t"<<((unsigned char)file)<<endl;
    }
    saving.close();
    Treepre_OrderPrac(head);
}


