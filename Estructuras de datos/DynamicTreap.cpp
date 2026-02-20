struct Treap{
  Treap *left, *right;
  int value, key, size, sum, add;
  bool rev;
  Treap(int value = 0): value(value), key(rand()), size(1), left(NULL), right(NULL), sum(value), add(0), rev(false){}
};
inline int nodeSize(Treap* T){return T ? T->size: 0;}
inline int nodeSum(Treap* T){return T ? T->sum + T->add * T->size : 0;}
inline void update(Treap* T){
  if(T){
    T->size = 1 + nodeSize(T->left) + nodeSize(T->right);
    T->sum = T->value + nodeSum(T->left) + nodeSum(T->right);
  }
}
void merge (Treap* &T, Treap* T1, Treap* T2) {
  if(!T1) T = T2;
  else if(!T2) T = T1;
  else if(T1->key > T2->key) merge(T1->right, T1->right, T2), T = T1;
  else merge(T2->left, T1, T2->left), T = T2;
  update(T);
}
void split (Treap* T, int x, Treap* &T1, Treap* &T2) {
  if(!T) return void(T1 = T2 = NULL);
  if(x < T->value) split(T->left, x, T1, T->left), T2 = T;
  else split(T->right, x, T->right, T2), T1 = T;
  update(T);
}
