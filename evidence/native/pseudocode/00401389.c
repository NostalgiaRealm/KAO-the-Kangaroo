// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401389

void thunk_FUN_004a4dc0(void)

{
  uint uVar1;
  
  if (DAT_00628bd0 != 0) {
    uVar1 = CallDLL();
    DAT_00628bd0 = 0;
    DAT_00628bcc = (uVar1 >> 3) - DAT_00628bc8;
  }
  return;
}


