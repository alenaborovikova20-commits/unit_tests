type Link = Option<Box<ANode>>;
struct ANode { key: i32, left: Link, right: Link, height: i32 }
#[derive(Default)]
pub struct AVLTree { root: Link }
fn height(n: &Link) -> i32 { n.as_ref().map_or(0, |n| n.height) }
fn factor(n: &ANode) -> i32 { height(&n.left) - height(&n.right) }
fn update(n: &mut ANode) { n.height = 1 + height(&n.left).max(height(&n.right)); }
fn rotate_right(mut y: Box<ANode>) -> Box<ANode> { let Some(mut x) = y.left.take() else { return y; }; y.left = x.right.take(); update(&mut y); x.right = Some(y); update(&mut x); x }
fn rotate_left(mut x: Box<ANode>) -> Box<ANode> { let Some(mut y) = x.right.take() else { return x; }; x.right = y.left.take(); update(&mut x); y.left = Some(x); update(&mut y); y }
fn balance(mut n: Box<ANode>) -> Box<ANode> { update(&mut n); let f = factor(&n); if f > 1 { if n.left.as_ref().is_some_and(|x| factor(x) < 0) { n.left = n.left.take().map(rotate_left); } return rotate_right(n); } if f < -1 { if n.right.as_ref().is_some_and(|x| factor(x) > 0) { n.right = n.right.take().map(rotate_right); } return rotate_left(n); } n }
fn insert(n: Link, key: i32) -> Box<ANode> { let Some(mut n) = n else { return Box::new(ANode { key, left: None, right: None, height: 1 }); }; if key < n.key { n.left = Some(insert(n.left.take(), key)); } else if key > n.key { n.right = Some(insert(n.right.take(), key)); } balance(n) }
fn min(n: &ANode) -> i32 { match &n.left { Some(left) => min(left), None => n.key } }
fn remove(n: Link, key: i32) -> Link { let mut n = n?; if key < n.key { n.left = remove(n.left.take(), key); } else if key > n.key { n.right = remove(n.right.take(), key); } else { if n.left.is_none() { return n.right; } if let Some(right) = &n.right { n.key = min(right); n.right = remove(n.right.take(), n.key); } else { return n.left; } } Some(balance(n)) }
fn preorder(n: &Link, out: &mut Vec<i32>) { if let Some(n) = n { out.push(n.key); preorder(&n.left, out); preorder(&n.right, out); } }
impl AVLTree {
    pub fn new() -> Self { Self::default() }
    pub fn insert(&mut self, key: i32) { self.root = Some(insert(self.root.take(), key)); }
    pub fn remove(&mut self, key: i32) { self.root = remove(self.root.take(), key); }
    pub fn get(&self, key: i32) -> bool { let mut n = self.root.as_deref(); while let Some(v) = n { if key == v.key { return true; } n = if key < v.key { v.left.as_deref() } else { v.right.as_deref() }; } false }
    pub fn preorder(&self) -> Vec<i32> { let mut out = Vec::new(); preorder(&self.root, &mut out); out }
    pub fn clear(&mut self) { self.root = None; }
}
