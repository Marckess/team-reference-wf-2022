struct Splay {
  int flip;
  Splay *parent, *pathParent, *left, *right;
  Splay() : parent(NULL), flip(0), pathParent(NULL) {
    left = right = NULL;
    fix();
  }
  void fix() { // O(1)
    if(left) left->parent = this;
    if(right) right->parent = this;
  }
  void push_flip() { // O(1)
    if(!flip) return;
    flip = 0;
    swap(left, right);
    if(left) left->flip ^= 1;
    if(right) right->flip ^= 1;
  }
  int up() { // O(1)
    return !parent ? -1 : (parent->left == this ? 0 : 1);
  }
  void zig(int c) { // O(log n)
    Splay *X = (!c ? left : right);
    if(X->parent = parent) {
      if(!up()) parent->left = X;
      else parent->right= X;
    }
    if(!c) {
      left = X->right;
      X->right = this;
    }
    else {
      right = X->left;
      X->left = this;
    }
    fix(); X->fix();
    if(parent) parent->fix();
    swap(pathParent, X->pathParent);
  }
  void zigzig(int c) { // O(log n)
    Splay *X = (!c ? left : right);
    Splay *Y = (!c ? X->left : X->right);
    if(Y->parent = parent) {
      if(!up()) parent->left = Y;
      else parent->right = Y;
    }
    if(!c) {
      left = X->right;
      X->left = Y->right;
      Y->right = X;
      X->right = this;
    } else {
      right = X->left;
      X->right = Y->left;
      Y->left = X;
      X->left = this;
    }
    fix(); X->fix(); Y->fix();
    if(parent) parent->fix();
    swap(pathParent, Y->pathParent);
  }
  void zigzag(int c) { // O(log n)
    Splay *X = (!c ? left : right);
    Splay *Y = (c ? X->left : X->right);

    if(Y->parent = parent) {
      if(!up()) parent->left = Y;
      else parent->right = Y;
    }
    if(!c) {
      left = Y->right;
      X->right = Y->left;
      Y->right = this;
      Y->left = X;
    } else {
      right = Y->left;
      X->left = Y->right;
      Y->left = this;
      Y->right = X;
    }
    fix(); X->fix(); Y->fix();
    if(parent) parent->fix();
    swap(pathParent, Y->pathParent);
  }
  Splay *splay() { // O(log n)
    for(push_flip(); parent; ) {
      if(parent->parent) parent->parent->push_flip();
      parent->push_flip();
      push_flip();

      int c1 = up();
      int c2 = parent->up();
      if(c2 == -1) parent->zig(c1);
      else if(c1 == c2) parent->parent->zigzig(c1);
      else parent->parent->zigzag(c2);
    }
    return this;
  }
  Splay *first() { // O(log n)
    push_flip();
    return left ? left->first() : splay();
  }
};
// Link Cut Tree
struct LinkCut {
  vector<Splay> node;
  LinkCut(int N) : node(N) {}
  void link(int u, int v) { // O(log n)
    make_root(v);
    node[v].pathParent = &node[u];
  }
  void cut(int u, int v) { // O(log n)
    make_root(u);
    node[v].splay();
    if(node[v].pathParent) node[v].pathParent = NULL;
    else {
      node[v].left->parent = NULL;
      node[v].left = NULL;
      node[v].fix();
    }
  }
  bool connected(int u, int v) { // O(log n)
    Splay *nu = access(u)->first();
    Splay *nv = access(v)->first();
    return nu == nv;
  }
  void make_root(int u) { // O(log n)
    access(u);
    node[u].splay();
    if(node[u].left) {
      node[u].left->parent = NULL;
      node[u].left->flip ^= 1;
      node[u].left->pathParent = &node[u];

      node[u].left = NULL;
      node[u].fix();
    }
  }
  Splay *access(int u) { // O(log n)
    Splay *x, *pp;
    for(x = node[u].splay(); x->pathParent; x = pp) {
      pp = x->pathParent->splay();
      x->pathParent = NULL;
      if(pp->right) {
        pp->right->parent = NULL;
        pp->right->pathParent = pp;
      }
      pp->right = x;
      pp->fix();
    }
    return x;
  }
};
