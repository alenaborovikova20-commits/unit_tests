use lab3_rust::{array::Array, flist::Flist, dlist::Dlist, queue::Queue, stack::Stack, avl::AVLTree, hash_table::{HashTable, Probe}};
fn main() -> Result<(), String> {
    let mut a=Array::new(); a.push("array"); println!("Array: {:?}",a.get(0));
    let mut a=Flist::new(); a.push("flist".into()); println!("Flist: {:?}",a.iter().collect::<Vec<_>>());
    let mut a=Dlist::new(); a.push("dlist".into()); println!("Dlist: {:?}",a.iter_reverse().collect::<Vec<_>>());
    let mut a=Queue::new(); a.push("queue".into()); println!("Queue: {:?}",a.pop());
    let mut a=Stack::new(); a.push("stack"); println!("Stack: {:?}",a.pop());
    let mut a=HashTable::new(17,Probe::Double,true); a.insert("hash",42)?; println!("HashTable: {:?}",a.get("hash"));
    let mut a=AVLTree::new(); a.insert(2); a.insert(1); a.insert(3); println!("AVLTree: {:?}",a.preorder()); Ok(())
}
