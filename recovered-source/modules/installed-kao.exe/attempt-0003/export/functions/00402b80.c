/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b80 thunk_FUN_004b0b60
 * Signature and identifiers may be inferred. Body: 00402b80-00402b84
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004b0b60(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  if (param_1 == 2) {
    DAT_006473b0 = 0;
  }
  else if (param_1 == 9) {
    DAT_006473b0 = 1;
  }
  else if (param_1 == 0xe) {
    DAT_006473b0 = 2;
  }
  else if (param_1 == 0x15) {
    DAT_006473b0 = 3;
  }
  else {
    DAT_006473b0 = (-(uint)(param_1 != 0x1a) & 0xfffffffb) + 4;
  }
  puVar2 = &DAT_00645304 + param_1 * 0x44;
  puVar3 = &DAT_0064522c;
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  DAT_006473e0 = (&DAT_00645324)[param_1 * 0x44];
  DAT_006473f0 = (&DAT_006452f4)[param_1 * 0x44];
  DAT_006473e8 = (&DAT_006452f0)[param_1 * 0x44];
  DAT_006473f8 = (&DAT_006452ec)[param_1 * 0x44];
  puVar2 = &DAT_00645328 + param_1 * 0x44;
  puVar3 = &DAT_00647368;
  for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  DAT_006473dc = (&DAT_00645348)[param_1 * 0x44];
  DAT_006473ec = (&DAT_00645300)[param_1 * 0x44];
  DAT_006473e4 = (&DAT_006452fc)[param_1 * 0x44];
  DAT_006473f4 = (&DAT_006452f8)[param_1 * 0x44];
  DAT_006473fc = _DAT_00644f74 & 0xff;
  DAT_00647400 = DAT_00644dd8 & 0xffff;
  DAT_00647404 = _DAT_00647344 & 0xff;
  DAT_00647408 = DAT_00645224;
  _DAT_00647364 = 1;
  _DAT_00644f6c = 1;
  return;
}

