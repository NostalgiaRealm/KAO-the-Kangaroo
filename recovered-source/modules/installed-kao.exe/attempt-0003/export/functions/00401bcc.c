/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401bcc thunk_FUN_004b0cf0
 * Signature and identifiers may be inferred. Body: 00401bcc-00401bd0
 * Decompiler message: 
 */

void thunk_FUN_004b0cf0(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_0064522c;
  puVar3 = &DAT_00645304 + param_1 * 0x44;
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  (&DAT_00645324)[param_1 * 0x44] = DAT_006473e0;
  (&DAT_006452f4)[param_1 * 0x44] = DAT_006473f0;
  (&DAT_006452f0)[param_1 * 0x44] = DAT_006473e8;
  (&DAT_006452ec)[param_1 * 0x44] = DAT_006473f8;
  puVar2 = &DAT_00647368;
  puVar3 = &DAT_00645328 + param_1 * 0x44;
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  (&DAT_00645348)[param_1 * 0x44] = DAT_006473dc;
  (&DAT_00645300)[param_1 * 0x44] = DAT_006473ec;
  (&DAT_006452fc)[param_1 * 0x44] = DAT_006473e4;
  (&DAT_006452f8)[param_1 * 0x44] = DAT_006473f4;
  DAT_00644f74 = (undefined1)DAT_006473fc;
  DAT_00644dd8._0_2_ = (undefined2)DAT_00647400;
  DAT_00647344 = (undefined1)DAT_00647404;
  DAT_006473d0 = 1;
  return;
}

