/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c76 thunk_FUN_0048d310
 * Signature and identifiers may be inferred. Body: 00401c76-00401c7a
 * Decompiler message: 
 */

void thunk_FUN_0048d310(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (*(int *)(param_1 + 0x54) == -1) {
    iVar1 = thunk_FUN_00496740(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc94,1,3);
    *(int *)(param_1 + 0x54) = iVar1;
    *(undefined1 *)(iVar1 + 0x20) = 2;
    uVar2 = CONCAT31((int3)((uint)iVar1 >> 8),*(undefined1 *)(*(int *)(param_1 + 0x54) + 0x21)) &
            0xfffffffe;
    *(char *)(*(int *)(param_1 + 0x54) + 0x21) = (char)uVar2;
    uVar3 = CONCAT22((short)(uVar2 >> 0x10),DAT_00578d1c._2_2_);
    *(uint *)(param_2 + 0x40) = (uint)DAT_00578d1c._2_2_;
    thunk_FUN_0048cde0(*(undefined4 *)(param_1 + 0x54),0,param_2,uVar3,1);
    thunk_FUN_004968c0(*(undefined4 *)(param_1 + 0x54),0,0,0,0,1,0xff,0,2,0,0xff,1);
    *(byte *)(*(int *)(param_1 + 0x54) + 0x21) = *(byte *)(*(int *)(param_1 + 0x54) + 0x21) | 1;
  }
  return;
}

