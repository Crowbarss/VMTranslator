// MultSquare.tst

load MultSquare.asm,
output-file MultSquare.out,
compare-to MultSquare.cmp,
output-list RAM[0]%D1.6.1 RAM[16]%D1.6.1 RAM[17]%D1.6.1;

repeat 2500 {
  ticktock;
}

output;
