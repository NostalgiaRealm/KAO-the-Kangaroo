/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045b814 FUN_0045b814
 * Signature and identifiers may be inferred. Body: 0045b814-0045b81f;0045b82f-0045b8ff
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x0045b83b) */

void FUN_0045b814(int *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  param_1[1] = 0;
  uVar1 = FUN_0045b93c();
  puVar2 = (undefined4 *)FUN_0045b900();
  if (puVar2 == (undefined4 *)0x0) {
    FUN_0045b940();
    iVar4 = *param_1;
    *(undefined4 *)(iVar4 + 0x14) = 0x35;
    *(undefined4 *)(iVar4 + 0x18) = 0;
    (**(code **)*param_1)();
  }
  *puVar2 = FUN_0045acf8;
  iVar4 = 1;
  puVar2[1] = FUN_0045ae28;
  puVar2[2] = FUN_0045aec8;
  puVar2[3] = FUN_0045af9c;
  puVar2[4] = FUN_0045b080;
  puVar2[5] = FUN_0045b0e8;
  puVar2[6] = FUN_0045b150;
  puVar2[7] = FUN_0045b440;
  puVar2[8] = FUN_0045b58c;
  puVar2[9] = FUN_0045b6d8;
  puVar2[10] = FUN_0045b7dc;
  puVar2[0xb] = uVar1;
  puVar3 = puVar2 + 0xd;
  do {
    iVar4 = iVar4 + -1;
    *puVar3 = 0;
    puVar3[2] = 0;
    puVar3 = puVar3 + -1;
  } while (-1 < iVar4);
  puVar2[0x10] = 0;
  puVar2[0x11] = 0;
  puVar2[0x12] = 0x50;
  param_1[1] = (int)puVar2;
  return;
}

