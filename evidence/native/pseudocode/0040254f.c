// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040254f

void thunk_FUN_004a2ac0(void)

{
  undefined *puVar1;
  
  thunk_FUN_004a2410(&DAT_005f4018,&DAT_005f4948,0x43800000,0xc,0xc,10);
  thunk_FUN_004a2670(&DAT_005f2e18,&DAT_005efbf0,0x43800000,0xc,0xc,10);
  puVar1 = &DAT_005f1f38;
  do {
    if (*(int *)(puVar1 + 0xb0) != 0) {
      thunk_FUN_004a2190(puVar1);
    }
    puVar1 = puVar1 + 0x1d4;
  } while ((int)puVar1 < 0x5f2dd8);
  FUN_004b532b(100);
  return;
}


