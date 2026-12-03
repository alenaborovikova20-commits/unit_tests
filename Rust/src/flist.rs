#[derive(Default)]
pub struct Flist {
    head: Option<Box<Node>>,
}
struct Node { key: String, next: Option<Box<Node>> }
impl Flist {
    pub fn new() -> Self { Self::default() }
    pub fn push(&mut self, key: String) { self.head = Some(Box::new(Node { key, next: self.head.take() })); }
    pub fn push_end(&mut self, key: String) { let mut link = &mut self.head; while let Some(node) = link { link = &mut node.next; } *link = Some(Box::new(Node { key, next: None })); }
    pub fn iter(&self) -> impl Iterator<Item = &String> { std::iter::successors(self.head.as_deref(), |n| n.next.as_deref()).map(|n| &n.key) }
    pub fn get(&self, key: &str) -> Option<usize> { self.iter().position(|v| v == key) }
    fn link(&mut self, index: usize) -> Option<&mut Option<Box<Node>>> { let mut link = &mut self.head; for _ in 0..index { link = &mut link.as_mut()?.next; } Some(link) }
    fn insert_at(&mut self, index: usize, key: String) -> bool { if let Some(link) = self.link(index) { *link = Some(Box::new(Node { key, next: link.take() })); true } else { false } }
    fn remove_at(&mut self, index: usize) -> Option<String> { let link = self.link(index)?; let node = link.take()?; *link = node.next; Some(node.key) }
    pub fn push_before(&mut self, index: usize, key: String) -> bool { if self.iter().nth(index).is_none() { return false; } self.insert_at(index, key) }
    pub fn push_after(&mut self, index: usize, key: String) -> bool { if self.iter().nth(index).is_none() { return false; } self.insert_at(index + 1, key) }
    pub fn del_head(&mut self) -> Option<String> { self.remove_at(0) }
    pub fn del_end(&mut self) -> Option<String> { let index = self.iter().count().checked_sub(1)?; self.remove_at(index) }
    pub fn del_before(&mut self, index: usize) -> Option<String> { self.iter().nth(index)?; self.remove_at(index.checked_sub(1)?) }
    pub fn del_after(&mut self, index: usize) -> Option<String> { self.remove_at(index.checked_add(1)?) }
    pub fn remove(&mut self, key: &str) -> bool { self.get(key).and_then(|i| self.remove_at(i)).is_some() }
    pub fn clear(&mut self) { while self.del_head().is_some() {} }
}
impl Drop for Flist { fn drop(&mut self) { self.clear(); } }
