// SumLoop.tst

load SumLoop.asm,
output-file SumLoop.out,
compare-to SumLoop.cmp,
output-list RAM[0]%D1.6.1 RAM[256]%D1.6.1 RAM[5]%D1.6.1 RAM[6]%D1.6.1;

set RAM[0] 256,

repeat 500 {
  ticktock;
}

output;
