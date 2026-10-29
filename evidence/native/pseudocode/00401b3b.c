// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401b3b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004352a0(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (DAT_0053eb78 != 0) {
    puVar1 = (undefined4 *)(DAT_0052620c + 100);
    do {
      thunk_FUN_0043bdb0(uVar2,puVar1 + -0x18);
      thunk_FUN_0043c5d0(uVar2,*(undefined1 *)(puVar1 + -0x19));
      thunk_FUN_0043bdf0(uVar2,*puVar1);
      thunk_FUN_0043be50(uVar2,puVar1[-4],
                         (float)((float10)(uint)puVar1[-6] * (float10)_DAT_004c7140),puVar1[-3],
                         (float)((float10)(uint)puVar1[-5] * (float10)_DAT_004c7140),puVar1[-2],
                         puVar1[-1]);
      thunk_FUN_0043c590(uVar2,*(undefined1 *)((int)puVar1 + -99),0x41c00000);
      thunk_FUN_0043d170(uVar2,*(undefined1 *)(puVar1 + 5));
      if (puVar1[2] == 0) {
        thunk_FUN_0043ca30(uVar2);
      }
      else {
        thunk_FUN_0043cac0();
      }
      thunk_FUN_0043d140(uVar2,puVar1[4]);
      thunk_FUN_0043d110(uVar2,puVar1[3]);
      puVar1 = puVar1 + 0x1f;
      uVar2 = uVar2 + 1;
    } while (uVar2 < DAT_0053eb78);
  }
  return;
}


