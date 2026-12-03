use crate::array::Array;

#[derive(Clone, Copy)]
pub enum Probe {
    Linear,
    Double,
}

enum Cell<V> {
    Empty,
    Deleted,
    Used(String, V),
}

pub struct HashTable<V> {
    cells: Array<Cell<V>>,
    size: usize,
    deleted: usize,
    method: Probe,
    grow: bool,
}

fn is_prime(n: usize) -> bool {
    let mut divisor = 2;
    while divisor <= n / divisor {
        if n % divisor == 0 {
            return false;
        }
        divisor += 1;
    }
    true
}

fn hash(key: &str, base: u64) -> u64 {
    let mut value = 0u64;
    for byte in key.bytes() {
        value = value.wrapping_mul(base).wrapping_add(u64::from(byte));
    }
    value
}

impl<V> HashTable<V> {
    pub fn new(capacity: usize, method: Probe, grow: bool) -> Self {
        let mut capacity = capacity.max(5);
        while !is_prime(capacity) {
            capacity += 1;
        }
        let mut cells = Array::with_capacity(capacity);
        for _ in 0..capacity {
            cells.push(Cell::Empty);
        }
        Self {
            cells,
            size: 0,
            deleted: 0,
            method,
            grow,
        }
    }

    pub fn len(&self) -> usize {
        self.size
    }

    pub fn method(&self) -> Probe { self.method }
    pub fn grow(&self) -> bool { self.grow }
    pub fn is_empty(&self) -> bool { self.size == 0 }

    pub fn capacity(&self) -> usize {
        self.cells.len()
    }

    fn locate(&self, key: &str, insert: bool, probes: &mut usize) -> Option<usize> {
        let capacity = self.capacity();
        let mut index = (hash(key, 31) % capacity as u64) as usize;
        let step = match self.method {
            Probe::Linear => 1,
            Probe::Double => 1 + (hash(key, 37) % (capacity - 1) as u64) as usize,
        };
        let mut deleted = None;
        for _ in 0..capacity {
            *probes += 1;
            match &self.cells[index] {
                Cell::Used(stored, _) if stored == key => return Some(index),
                Cell::Empty => {
                    return if insert {
                        deleted.or(Some(index))
                    } else {
                        None
                    }
                }
                Cell::Deleted if deleted.is_none() => deleted = Some(index),
                _ => {}
            }
            index = (index + step) % capacity;
        }
        if insert {
            deleted
        } else {
            None
        }
    }

    pub fn get(&self, key: &str) -> Option<&V> {
        self.get_measured(key, &mut 0)
    }

    pub fn get_measured(&self, key: &str, probes: &mut usize) -> Option<&V> {
        match &self.cells[self.locate(key, false, probes)?] {
            Cell::Used(_, value) => Some(value),
            _ => None,
        }
    }

    pub fn insert(&mut self, key: &str, value: V) -> Result<(), String> {
        self.insert_measured(key, value, &mut 0)
    }

    pub fn insert_measured(
        &mut self,
        key: &str,
        value: V,
        probes: &mut usize,
    ) -> Result<(), String> {
        let mut index = self.locate(key, true, probes);
        if let Some(pos) = index {
            if let Cell::Used(_, stored) = &mut self.cells[pos] {
                *stored = value;
                return Ok(());
            }
        }
        let capacity = self.capacity();
        let limit = (7 * capacity as u64 + 9) / 10;
        let next_size = self.size as u64 + 1;
        if self.grow && next_size + self.deleted as u64 >= limit {
            let capacity = if next_size >= limit {
                capacity
                    .checked_mul(2)
                    .ok_or("Хеш-таблица слишком велика")?
            } else {
                capacity
            };
            let mut fresh = Self::new(capacity, self.method, self.grow);
            for i in 0..self.capacity() {
                if let Cell::Used(key, value) = std::mem::replace(&mut self.cells[i], Cell::Empty) {
                    let pos = fresh.locate(&key, true, &mut 0).expect("Свободная ячейка после расширения");
                    fresh.store(pos, key, value);
                }
            }
            *self = fresh;
            index = self.locate(key, true, probes);
        }
        let index = index.ok_or("Хеш-таблица заполнена")?;
        self.store(index, key.to_owned(), value);
        Ok(())
    }

    fn store(&mut self, index: usize, key: String, value: V) {
        if matches!(&self.cells[index], Cell::Deleted) {
            self.deleted -= 1;
        }
        self.cells[index] = Cell::Used(key, value);
        self.size += 1;
    }

    pub fn remove(&mut self, key: &str) -> bool {
        if let Some(index) = self.locate(key, false, &mut 0) {
            self.cells[index] = Cell::Deleted;
            self.size -= 1;
            self.deleted += 1;
            true
        } else {
            false
        }
    }

    pub fn keys(&self) -> impl Iterator<Item = &str> {
        self.cells.iter().filter_map(|cell| match cell {
            Cell::Used(key, _) => Some(key.as_str()),
            _ => None,
        })
    }
}
