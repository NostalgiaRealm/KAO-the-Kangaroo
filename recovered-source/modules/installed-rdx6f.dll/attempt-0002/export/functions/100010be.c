/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010be thunk_FUN_10003020
 * Signature and identifiers may be inferred. Body: 100010be-100010c2
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl thunk_FUN_10003020(int param_1)

{
  uint uVar1;
  uint auStack_18 [6];
  
  auStack_18[0] = 1;
  auStack_18[1] = 2;
  auStack_18[2] = 4;
  auStack_18[3] = 0x10;
  auStack_18[4] = 0x18;
  auStack_18[5] = 0x20;
  uVar1 = 0;
  do {
    if ((*(uint *)(param_1 + 0xa4) & *(uint *)((int)auStack_18 + uVar1)) != 0) {
      *(undefined4 *)(param_1 + 0x2f94) = *(undefined4 *)((int)auStack_18 + uVar1 + 0xc);
      _DAT_100de0b0 = *(undefined4 *)(param_1 + 0x10);
      _DAT_100de0b4 = *(undefined4 *)(param_1 + 0x14);
      _DAT_100de0b8 = *(undefined4 *)(param_1 + 0x18);
      _DAT_100de0bc = *(undefined4 *)(param_1 + 0x1c);
      (**(code **)(*DAT_100bed30 + 0x20))(DAT_100bed30,0,0,param_1,thunk_FUN_10002e70);
    }
    uVar1 = uVar1 + 4;
  } while (uVar1 < 0xc);
  if (*(int *)(param_1 + 0xa0) == 0) {
    *(undefined4 *)(param_1 + 0x2fa4) = 0;
  }
  return;
}

