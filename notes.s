void main(void) {
  // save register ra (ret addr) and s0 (frame ptr)
  // by pushing onto the stack
  24:	1141                	addi	sp,sp,-16
  26:	e406                	sd	ra,8(sp) 
  28:	e022                	sd	s0,0(sp)
  // frame_ptr = old sp
  2a:	0800                	addi	s0,sp,16
  printf("%d %d\n", f(8)+1, 13);
  // set args 1 and 2
  // 13 into a2
  // 12 into a1
  2c:	4635                	li	a2,13
  2e:	45b1                	li	a1,12
  // clear a0 before setting arg 0?
  30:	00000517          	auipc	a0,0x0
  // set arg 0
  // addr of format str "%d %d\n" into a0
  34:	7e050513          	addi	a0,a0,2016 # 810 <malloc+0xfc>
  38:	00000097          	auipc	ra,0x0
  // pc =  1568 + ra
  // but why 1568 ??
  // why not jalr 658 ?
  // answer: the exact address is not known at compile time
  // but the offset is
  // ra = pc + 4
  3c:	620080e7          	jalr	1568(ra) # 658 <printf>
  exit(0);
  // set arg 0 for exit()
  // push 0 into a0
  40:	4501                	li	a0,0
  42:	00000097          	auipc	ra,0x0
  // call exit()
  46:	2b0080e7          	jalr	688(ra) # 2f2 <exit>

