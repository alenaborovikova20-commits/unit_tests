use std::ops::{Index, IndexMut};

pub struct Array<T> {
    data: Box<[Option<T>]>,
    len: usize,
}

impl<T> Array<T> {
    pub fn new() -> Self {
        Self::with_capacity(0)
    }


    pub fn with_capacity(capacity: usize) -> Self {
        let data = std::iter::repeat_with(|| None).take(capacity).collect::<Box<[_]>>();
        Self { data, len: 0 }
    }

    
    pub fn len(&self) -> usize {
        self.len
    }

    
    pub fn push(&mut self, value: T) {
        if self.len == self.data.len() {
            let mut bigger = Self::with_capacity(self.len.max(2) * 2);
            for i in 0..self.len {
                bigger.data[i] = self.data[i].take();
            }
            bigger.len = self.len;
            *self = bigger;
        }
        self.data[self.len] = Some(value);
        self.len += 1;
    }

    pub fn is_empty(&self) -> bool { self.len == 0 }
    pub fn insert(&mut self, index: usize, value: T) -> Result<(), String> {
        if index > self.len { return Err("Неверный индекс".into()); }
        self.push(value);
        for i in (index..self.len - 1).rev() { self.data.swap(i, i + 1); }
        Ok(())
    }
    pub fn remove(&mut self, index: usize) -> Option<T> {
        if index >= self.len { return None; }
        let value = self.data[index].take();
        for i in index..self.len - 1 { self.data.swap(i, i + 1); }
        self.len -= 1;
        value
    }
    pub fn get(&self, index: usize) -> Option<&T> { self.data.get(index)?.as_ref() }
 
    pub fn set(&mut self, index: usize, value: T) -> Result<(), String> {
        if index >= self.len { return Err("Неверный индекс".into()); }
        self.data[index] = Some(value); Ok(())
    }

    pub fn clear(&mut self) { *self = Self::new(); }

    pub fn iter(&self) -> impl Iterator<Item = &T> {
        self.data[..self.len]
            .iter()
            .map(|cell| cell.as_ref().unwrap())
    }
}

impl<T> Index<usize> for Array<T> {
    type Output = T;

    fn index(&self, index: usize) -> &T {
        self.data[..self.len][index].as_ref().unwrap()
    }
}

impl<T> IndexMut<usize> for Array<T> {
    fn index_mut(&mut self, index: usize) -> &mut T {
        self.data[..self.len][index].as_mut().unwrap()
    }
}

impl<T> Default for Array<T> { fn default() -> Self { Self::new() } }
