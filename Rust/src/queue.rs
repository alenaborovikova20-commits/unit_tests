use crate::dlist::Dlist;
#[derive(Default)]
pub struct Queue { list: Dlist }
impl Queue {
    pub fn new() -> Self { Self::default() }
    pub fn push(&mut self, value: String) { self.list.push_end(value); }
    pub fn pop(&mut self) -> Option<String> { self.list.del_head() }
    pub fn front(&self) -> Option<&String> { self.list.iter().next() }
    pub fn iter(&self) -> impl Iterator<Item = &String> { self.list.iter() }
    pub fn clear(&mut self) { self.list.clear(); }
}
