#include <iostream>
#include <vector>
#include <ctime>
#include <string>
using namespace std;
template <typename T>
struct MyHash;
template <>
struct MyHash<std::string> {
    size_t operator()(const std::string& key) const {
        size_t hash = 5381;
        for (char c : key) {
            hash = ((hash << 5) + hash) + c;
        }
        return hash;
    }
};
template <>
struct MyHash<int> {
    size_t operator()(const int& key) const {
        return static_cast<size_t>(key);
    }
};
template <typename K, typename V>
class HashMap {
private:
    struct Node {
        K key;
        V value;
        Node* next;
        Node(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };
    std::vector<Node*> buckets; // The array of linked lists (buckets)
    size_t num_elements;
    size_t bucket_count;
    size_t get_bucket_index(const K& key) const {
        return MyHash<K>{}(key) % bucket_count;
    }
    void rehash() {
        size_t old_bucket_count = bucket_count;
        std::vector<Node*> old_buckets = buckets;
        bucket_count *= 2;
        buckets.assign(bucket_count, nullptr);
        for (size_t i = 0; i < old_bucket_count; ++i) {
            Node* current = old_buckets[i];
            while (current != nullptr) {
                Node* next_node = current->next; // Save the next node in the old list
                size_t new_index = get_bucket_index(current->key);
                current->next = buckets[new_index];
                buckets[new_index] = current;
                current = next_node; // Move to the next node to rehash
            }
        }
    }
public:
    HashMap(size_t initial_size = 16) {
        bucket_count = initial_size;
        num_elements = 0;
        buckets.resize(bucket_count, nullptr);
    }
    HashMap(const HashMap& other) {
        bucket_count = other.bucket_count;
        num_elements = other.num_elements;
        buckets.resize(bucket_count, nullptr);
        for (size_t i = 0; i < bucket_count; ++i) {
            Node* other_current = other.buckets[i];
            Node** my_current_ptr = &buckets[i]; // Pointer to the pointer we are linking
            while (other_current != nullptr) {
                Node* new_node = new Node(other_current->key, other_current->value);
                *my_current_ptr = new_node; // Link the new node into our list
                my_current_ptr = &new_node->next; // Move to the next link
                other_current = other_current->next; // Move to the next source node
            }
        }
    }
    ~HashMap() {
        for (size_t i = 0; i < bucket_count; ++i) {
            Node* current = buckets[i];
            while (current != nullptr) {
                Node* to_delete = current;
                current = current->next;
                delete to_delete;
            }
        }
    }
    V& operator[](const K& key) {
        if ((double)num_elements / bucket_count > 0.75) {
            rehash();
        }
        size_t index = get_bucket_index(key);
        Node* current = buckets[index];
        while (current != nullptr) {
            if (current->key == key) {
                return current->value; // Key found, return its value
            }
            current = current->next;
        }
        V new_value = V{};
        Node* new_node = new Node(key, new_value);
        new_node->next = buckets[index];
        buckets[index] = new_node;
        num_elements++;
        return new_node->value; // Return a reference to the new node's value
    }
    V* find(const K& key) {
         size_t index = get_bucket_index(key);
         Node* current = buckets[index];
         while (current != nullptr) {
             if (current->key == key) {
                 return &(current->value); // Found it, return pointer to value
             }
             current = current->next;
         }
         return nullptr; // Not found
    }
};
struct HeapItem {
    int key;
    std::string filename;
};
class MaxHeap {
public:
    std::vector<HeapItem> heap_array;
private:
    HashMap<std::string, int> filename_to_index;
    int parent(int i) { return (i - 1) / 2; }
    int left_child(int i) { return 2 * i + 1; }
    int right_child(int i) { return 2 * i + 2; }
    void swapy(int i, int j, std::vector<HeapItem>& v) {
        std::swap(v[i], v[j]);
        filename_to_index[v[i].filename] = i;
        filename_to_index[v[j].filename] = j;
    }
    void heapify_down(int i, std::vector<HeapItem>& v) {
        int largest = i;
        int l = left_child(i);
        int r = right_child(i);
        if (l < v.size() && v[l].key > v[largest].key) {
            largest = l;
        }
        if (r < v.size() && v[r].key > v[largest].key) {
            largest = r;
        }
        if (largest != i) {
            swapy(i, largest, v);
            heapify_down(largest, v);
        }
    }
    void heapify_up(int i) {
        while (i > 0 && heap_array[parent(i)].key < heap_array[i].key) {
            swapy(i, parent(i), heap_array);
            i = parent(i);
        }
    }
    void heapify_down_on_copy(int i, std::vector<HeapItem>& v, int heap_size) {
        int largest = i;
        int l = left_child(i);
        int r = right_child(i);
        if (l < heap_size && v[l].key > v[largest].key) {
            largest = l;
        }
        if (r < heap_size && v[r].key > v[largest].key) {
            largest = r;
        }
        if (largest != i) {
            std::swap(v[i], v[largest]);
            heapify_down_on_copy(largest, v, heap_size);
        }
    }
public:
    void insert(const std::string& filename, int key) {
        int i = heap_array.size();
        heap_array.push_back({key, filename});
        filename_to_index[filename] = i;
        heapify_up(i);
    }
    void update_key(const std::string& filename, int new_key) {
        if (filename_to_index.find(filename) == nullptr) {
            insert(filename, new_key);
            return;
        }
        int i = filename_to_index[filename];
        int old_key = heap_array[i].key;
        heap_array[i].key = new_key;

        if (new_key > old_key) {
            heapify_up(i);
        } else if (new_key < old_key) {
            heapify_down(i, heap_array);
        }
    }
    std::vector<std::string> show_top_k(int k) {
        if (heap_array.empty()) {
            return {};
        }

        std::vector<HeapItem> heap_copy = heap_array;
        std::vector<std::string> top_files;
        int current_heap_size = heap_copy.size();
        int items_to_extract = (k > current_heap_size) ? current_heap_size : k;

        for (int i = 0; i < items_to_extract; ++i) {
            // The largest item is always at the root of the copied heap.
            top_files.push_back(heap_copy[0].filename);

            // "Remove" the top by swapping with the last and reducing the size.
            std::swap(heap_copy[0], heap_copy[current_heap_size - 1]);
            current_heap_size--;

            // Restore the heap property on the smaller, copied heap.
            heapify_down_on_copy(0, heap_copy, current_heap_size);
        }
        return top_files;
    }

    bool is_empty() { return heap_array.empty(); }
    int size() { return heap_array.size(); }
};
class TreeNode
{
public:
    int version_id ;
    std::string content ;
    std::string message ; // Empty if not a snapshot
    time_t created_timestamp ;
    time_t snapshot_timestamp ; // Null if not a snapshot
    TreeNode * parent ;
    std::vector < TreeNode *> children ;
    TreeNode(TreeNode* par=nullptr,string s=""){
        content=s;
        version_id=0;
        snapshot_timestamp=0;
        created_timestamp=time(nullptr);
        message="";
        parent=par;
        children={};
    }
};      
class File{
private:
    TreeNode* root;
    TreeNode* active_version;
    HashMap <int,TreeNode*> m;
public:
    int total_versions ;
    File(){ 
        root= new TreeNode();
        active_version=root;
        total_versions=0;
        root->version_id=total_versions;
        m[total_versions]=root;
        this->snapshot();
    }
    void read(){
        std::cout<<active_version->content<<endl;
    }
    bool insert(string s){
        if(active_version->snapshot_timestamp==0){
            active_version->content+=s;
        }else{
            TreeNode* temp = new TreeNode(active_version,s);
            active_version->children.push_back(temp);
            total_versions++;
            temp->version_id=total_versions;
            m[total_versions]=temp;
            active_version=temp;
            return true;
        }return false;
    }
    bool update(string s){
        if(active_version->snapshot_timestamp==0){
            active_version->content=s;
        }else{
            TreeNode* temp = new TreeNode(active_version);
            active_version->children.push_back(temp);
            total_versions++;
            temp->version_id=total_versions;
            m[total_versions]=temp;
            active_version=temp;
            return true;
        }return false;
    }
    void snapshot(string msg=""){
        active_version->snapshot_timestamp=time(nullptr);
        active_version->message=msg;
    }
    void rollback(int id){
        if(id==-1){
            if(active_version->parent){
                active_version=active_version->parent;
            }else{
                cout<<"CANNOT ROLLBACK FROM ROOT VERSION, Please try again."<<endl;
            }
        }else{
        if(m.find(id)!=nullptr){
            active_version=m[id];
        }else{
            cout<<"INVALID ID, PLease try again."<<endl;
        }}
    }
    void history(){
        TreeNode* temp=active_version;
        while(temp!=nullptr){
            if(temp->snapshot_timestamp){
            cout<<"version id: "<<temp->version_id<<", snapshot time: "<<ctime(&(temp->snapshot_timestamp))<<", message: "<<temp->message<<endl;
            }temp=temp->parent;
        }
    }
};
bool digit(string s){
    for(char c:s){
        if(c>'9'||c<'0'){
            return false;
        }
    }return true;
}
int main(){
    string s;
    HashMap<string,File> files;
    MaxHeap versionheap;
    MaxHeap timeheap;
    while(s!="quit"){
        getline(cin,s);
        string temp="";
        int i=0;
        for(i=0;i<s.size();i++){
            if(s[i]==' '){break;}
            temp.push_back(s[i]);
        }
        if(temp=="CREATE"){
            temp="";
            for(int j=i+1;j<s.size();j++){
                if(s[j]==' '){
                    cout<<"SPACES NOT ALLLOWED IN FILE NAME, Please try again."<<endl;
                    continue;
                }
                temp.push_back(s[j]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }
            if(files.find(temp)!=nullptr){
                cout<<"File already exists, Please try again."<<endl;
                continue;
            }
            files[temp];
            versionheap.insert(temp,files[temp].total_versions);
            timeheap.insert(temp,time(nullptr));
        }
        else if(temp=="READ"){
            temp="";
            for(int j=i+1;j<s.size();j++){
                if(s[j]==' '){
                    cout<<"SPACES NOT ALLLOWED IN FILE NAME, Please try again."<<endl;
                    temp="";
                    continue;
                }
                temp.push_back(s[j]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }else{
            if(files.find(temp)!=nullptr){
            files[temp].read();}
            else{
                cout<<"INVALID FILE NAME, Please try again."<<endl;
            }}
        }
        else if(temp=="INSERT"){
            temp="";
            string sent="";
            for(i=i+1;i<s.size();i++){
                if(s[i]==' '){break;}
                temp.push_back(s[i]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }
            for(i=i+1;i<s.size();i++){
                sent.push_back(s[i]);
            }
            if(files.find(temp)==nullptr){
                cout<<"File not found, Pleasw Try again with correct file name."<<endl;
                continue;
            }
            if(files[temp].insert(sent)){
                versionheap.update_key(temp,files[temp].total_versions);
            }
            timeheap.update_key(temp,time(nullptr));
        }
        else if(temp=="UPDATE"){
            temp="";
            string sent="";
            for(i=i+1;i<s.size();i++){
                if(s[i]==' '){break;}
                temp.push_back(s[i]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }
            for(i=i+1;i<s.size();i++){ 
                sent.push_back(s[i]);
            }
            if(files.find(temp)==nullptr){
                cout<<"File not found"<<endl;
                continue;
            }
            if(files[temp].update(sent)){
                versionheap.update_key(temp,files[temp].total_versions);
            }
            timeheap.update_key(temp,time(nullptr));
        }
        else if(temp=="SNAPSHOT"){
            temp="";
            string sent="";
            for(i=i+1;i<s.size();i++){
                if(s[i]==' '){break;}
                temp.push_back(s[i]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }
            for(i=i+1;i<s.size();i++){
                sent.push_back(s[i]);
            }
            if(files.find(temp)==nullptr){
                cout<<"File not found"<<endl;
                continue;
            }
            files[temp].snapshot(sent);
            timeheap.update_key(temp,time(nullptr));
        }
        else if(temp=="ROLLBACK"){
            temp="";
            string sent="";
            for(i=i+1;i<s.size();i++){
                if(s[i]==' '){break;}
                temp.push_back(s[i]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }
            for(i=i+1;i<s.size();i++){
                sent.push_back(s[i]);
            }
            if(files.find(temp)==nullptr){
                cout<<"File not found"<<endl;
                continue;
            }
            if(digit(sent)){
                if(sent==""){
                    files[temp].rollback(-1);
                }else{
                    files[temp].rollback(stoi(sent));
                }
            }else{
                cout<<"INVALID ID, Please Try Again."<<endl;
            }
        }
        else if(temp=="HISTORY"){
            temp="";
            for(int j=i+1;j<s.size();j++){
                if(s[j]==' '){
                    cout<<"SPACES NOT ALLLOWED IN FILE NAME, Please try again."<<endl;
                    continue;
                }
                temp.push_back(s[j]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }
            if(files.find(temp)==nullptr){
                cout<<"File not found"<<endl;
                continue;
            }
            files[temp].history();
        }
        else if(temp=="RECENT_FILES"){
            temp="";
            for(int j=i+1;j<s.size();j++){
                if(s[j]==' '){
                    cout<<"SPACES NOT ALLLOWED IN FILE NAME, Please try again."<<endl;
                    continue;
                }
                temp.push_back(s[j]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }
            if(digit(temp)&&temp!=""){
                int n=stoi(temp);
                n=(n>versionheap.size())?versionheap.size():n;
                vector<string> v=timeheap.show_top_k(n);
                for(string t:v){
                    cout<<t<<' ';
                }cout<<endl;
            }else{
                cout<<"INVALID INPUT FOR NUMS"<<endl;
            }
        }
        else if(temp=="BIGGEST_TREES"){
            temp="";
            for(int j=i+1;j<s.size();j++){
                if(s[j]==' '){
                    cout<<"SPACES NOT ALLLOWED IN FILE NAME, Please try again."<<endl;
                    continue;
                }
                temp.push_back(s[j]);
            }
            if(temp.empty()){
                cout<<"INVALID COMMAND, Please try again."<<endl;
                continue;
            }
            if(digit(temp)&&(!temp.empty())){
                int n=stoi(temp);
                n=(n>versionheap.size())?versionheap.size():n;
                vector<string> v=versionheap.show_top_k(n);
                for(string t:v){
                    cout<<t<<' ';
                }cout<<endl;
            }else{
                cout<<"INVALID NUMBER,Please try again"<<endl;
            }
        }
        else if(temp=="quit"||temp=="QUIT"||temp=="Q"||temp=="q"||temp=="QUIT/quit/Q/q"){
            break;
        }
        else{
            cout<<"INVALID INPUT, PLEASE TRY AGAIN or TYPE 'QUIT/quit/Q/q' TO END THE PROGRAM"<<endl;
            }
    }
    return 0;
}