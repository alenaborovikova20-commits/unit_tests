use lab3_rust::{array::Array, flist::Flist, dlist::Dlist, queue::Queue, stack::Stack, avl::AVLTree, hash_table::{HashTable, Probe}};
use std::{time::Instant, hint::black_box};
fn measure(name: &str, f: impl FnOnce()) { let start=Instant::now(); f(); println!("{name}: {:?}",start.elapsed()); }
fn main() { const N: i32=10000;
    measure("Array",|| { let mut a=Array::new(); for i in 0..N { a.push(i); } black_box(a); });
    measure("Flist",|| { let mut a=Flist::new(); for i in 0..N { a.push(i.to_string()); } black_box(a); });
    measure("Dlist",|| { let mut a=Dlist::new(); for i in 0..N { a.push_end(i.to_string()); } black_box(a); });
    measure("Queue",|| { let mut a=Queue::new(); for i in 0..N { a.push(i.to_string()); } while a.pop().is_some() {} });
    measure("Stack",|| { let mut a=Stack::new(); for i in 0..N { a.push(i); } while a.pop().is_some() {} });
    measure("HashTable",|| { let mut a=HashTable::new(17,Probe::Double,true); for i in 0..N { a.insert(&i.to_string(),i).expect("insert"); } black_box(a); });
    measure("AVLTree",|| { let mut a=AVLTree::new(); for i in 0..N { a.insert(i); } black_box(a); });
}
