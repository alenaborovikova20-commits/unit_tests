use std::io::{self, BufRead, Write};
use crate::{array::Array, flist::Flist, dlist::Dlist, queue::Queue, stack::Stack, avl::AVLTree, hash_table::{HashTable, Probe}};
fn invalid() -> io::Error { io::Error::new(io::ErrorKind::InvalidData, "Некорректный формат") }
fn line(input: &mut impl BufRead) -> io::Result<String> { let mut s = String::new(); if input.read_line(&mut s)? == 0 { return Err(invalid()); } Ok(s.trim_end_matches('\n').trim_end_matches('\r').to_owned()) }
fn count(input: &mut impl BufRead) -> io::Result<usize> { let n = line(input)?.parse::<usize>().map_err(|_| invalid())?; if n > 1_000_000 { return Err(invalid()); } Ok(n) }
fn write_string(out: &mut impl Write, s: &str) -> io::Result<()> { writeln!(out, "{}", s.len())?; out.write_all(s.as_bytes())?; writeln!(out) }
fn read_string(input: &mut impl BufRead) -> io::Result<String> { let n = count(input)?; let mut bytes = vec![0; n]; input.read_exact(&mut bytes)?; if !line(input)?.is_empty() { return Err(invalid()); } String::from_utf8(bytes).map_err(|_| invalid()) }
pub trait Text: Sized {
    fn save(&self, out: &mut impl Write) -> io::Result<()>;
    fn load(&mut self, input: &mut impl BufRead) -> io::Result<()>;
}
fn save_strings<'a>(values: impl Iterator<Item=&'a String>, out: &mut impl Write) -> io::Result<()> { let values: Vec<_> = values.collect(); writeln!(out, "{}", values.len())?; for s in values { write_string(out, s)?; } Ok(()) }
macro_rules! sequence { ($ty:ty, $push:ident) => { impl Text for $ty {
    fn save(&self, out: &mut impl Write) -> io::Result<()> { save_strings(self.iter(), out) }
    fn load(&mut self, input: &mut impl BufRead) -> io::Result<()> { let mut fresh = Self::new(); for _ in 0..count(input)? { fresh.$push(read_string(input)?); } *self = fresh; Ok(()) }
} }; }
sequence!(Array<String>, push);
sequence!(Flist, push_end);
sequence!(Dlist, push_end);
sequence!(Queue, push);
impl Text for Stack<String> {
    fn save(&self, out: &mut impl Write) -> io::Result<()> { save_strings(self.iter(), out) }
    fn load(&mut self, input: &mut impl BufRead) -> io::Result<()> { let mut values = Array::new(); for _ in 0..count(input)? { values.push(read_string(input)?); } let mut fresh = Self::new(); while !values.is_empty() { if let Some(v) = values.remove(values.len()-1) { fresh.push(v); } } *self = fresh; Ok(()) }
}
impl Text for AVLTree {
    fn save(&self, out: &mut impl Write) -> io::Result<()> { let values = self.preorder(); writeln!(out, "{}", values.len())?; for v in values { writeln!(out, "{v}")?; } Ok(()) }
    fn load(&mut self, input: &mut impl BufRead) -> io::Result<()> { let mut fresh = Self::new(); for _ in 0..count(input)? { fresh.insert(line(input)?.parse().map_err(|_| invalid())?); } *self = fresh; Ok(()) }
}
impl Text for HashTable<i64> {
    fn save(&self, out: &mut impl Write) -> io::Result<()> { writeln!(out, "{}", self.capacity())?; writeln!(out, "{}", match self.method() { Probe::Linear => 0, Probe::Double => 1 })?; writeln!(out, "{}", self.grow())?; writeln!(out, "{}", self.len())?; for k in self.keys() { write_string(out, k)?; writeln!(out, "{}", self.get(k).ok_or_else(invalid)?)?; } Ok(()) }
    fn load(&mut self, input: &mut impl BufRead) -> io::Result<()> { let capacity = count(input)?; let method = match line(input)?.as_str() { "0" => Probe::Linear, "1" => Probe::Double, _ => return Err(invalid()) }; let grow = line(input)?.parse().map_err(|_| invalid())?; let mut fresh = Self::new(capacity, method, grow); for _ in 0..count(input)? { let k = read_string(input)?; let v = line(input)?.parse().map_err(|_| invalid())?; fresh.insert(&k, v).map_err(|_| invalid())?; } *self = fresh; Ok(()) }
}
