use crate::array::Array;
struct DNode { key: String, prev: Option<usize>, next: Option<usize> }
#[derive(Default)]
pub struct Dlist { nodes: Array<Option<DNode>>, head: Option<usize>, tail: Option<usize> }
impl Dlist {
    pub fn new() -> Self { Self::default() }
    fn node(&self, i: usize) -> Option<&DNode> { self.nodes.get(i)?.as_ref() }
    fn insert(&mut self, prev: Option<usize>, next: Option<usize>, key: String) -> usize {
        let i = self.nodes.len(); self.nodes.push(Some(DNode { key, prev, next }));
        if let Some(p) = prev { if let Some(n) = &mut self.nodes[p] { n.next = Some(i); } } else { self.head = Some(i); }
        if let Some(p) = next { if let Some(n) = &mut self.nodes[p] { n.prev = Some(i); } } else { self.tail = Some(i); }
        i
    }
    pub fn push(&mut self, key: String) { self.insert(None, self.head, key); }
    pub fn push_end(&mut self, key: String) { self.insert(self.tail, None, key); }
    pub fn push_before(&mut self, i: usize, key: String) -> bool { if let Some(n) = self.node(i) { self.insert(n.prev, Some(i), key); true } else { false } }
    pub fn push_after(&mut self, i: usize, key: String) -> bool { if let Some(n) = self.node(i) { self.insert(Some(i), n.next, key); true } else { false } }
    fn remove_at(&mut self, i: usize) -> Option<String> { self.node(i)?; let n = self.nodes[i].take()?;
        if let Some(p) = n.prev { if let Some(v) = &mut self.nodes[p] { v.next = n.next; } } else { self.head = n.next; }
        if let Some(p) = n.next { if let Some(v) = &mut self.nodes[p] { v.prev = n.prev; } } else { self.tail = n.prev; } Some(n.key) }
    pub fn del_head(&mut self) -> Option<String> { self.remove_at(self.head?) }
    pub fn del_end(&mut self) -> Option<String> { self.remove_at(self.tail?) }
    pub fn del_before(&mut self, i: usize) -> Option<String> { self.remove_at(self.node(i)?.prev?) }
    pub fn del_after(&mut self, i: usize) -> Option<String> { self.remove_at(self.node(i)?.next?) }
    fn indices(&self, reverse: bool) -> impl Iterator<Item = usize> + '_ { std::iter::successors(if reverse { self.tail } else { self.head }, move |i| { let n = self.node(*i)?; if reverse { n.prev } else { n.next } }) }
    pub fn iter(&self) -> impl Iterator<Item = &String> { self.indices(false).filter_map(|i| self.node(i).map(|n| &n.key)) }
    pub fn iter_reverse(&self) -> impl Iterator<Item = &String> { self.indices(true).filter_map(|i| self.node(i).map(|n| &n.key)) }
    pub fn get(&self, key: &str) -> Option<usize> { self.indices(false).find(|i| self.node(*i).is_some_and(|n| n.key == key)) }
    pub fn get_reverse(&self, key: &str) -> Option<usize> { self.indices(true).find(|i| self.node(*i).is_some_and(|n| n.key == key)) }
    pub fn remove(&mut self, key: &str) -> bool { self.get(key).and_then(|i| self.remove_at(i)).is_some() }
    pub fn clear(&mut self) { *self = Self::new(); }
}
