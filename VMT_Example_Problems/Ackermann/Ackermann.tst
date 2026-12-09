// Ackermann.tst

load Ackermann.asm,
output-file Ackermann.out,
compare-to Ackermann.cmp,
output-list RAM[0]%D1.6.1 RAM[16]%D1.6.1 RAM[17]%D1.6.1 RAM[18]%D1.6.1;

repeat 400000 {
  ticktock;
}

output;
