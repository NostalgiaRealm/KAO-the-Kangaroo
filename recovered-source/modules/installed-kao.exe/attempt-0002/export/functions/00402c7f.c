/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c7f thunk_FUN_004af730
 * Signature and identifiers may be inferred. Body: 00402c7f-00402c83
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004af730(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  if (0 < DAT_006473c0) {
    puVar1 = &DAT_006452f4;
    iVar2 = DAT_006473c0;
    do {
      puVar1[-0x24] = 0;
      *puVar1 = 0;
      puVar1[-1] = 0;
      puVar1[-2] = 0;
      puVar1[3] = 0;
      puVar1[2] = 0;
      puVar1[1] = 0;
      puVar1[0xc] = 0;
      puVar1[0x15] = 0;
      puVar1 = puVar1 + 0x44;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  DAT_006473c4 = 0;
  DAT_00647350 = 0;
  DAT_00644f74 = 3;
  DAT_00647354 = 0;
  DAT_00644dd8._0_2_ = 0;
  _DAT_00647358 = 0;
  DAT_006473d0 = 0;
  _DAT_0064735c = 0;
  DAT_00644f70 = 0xffffffff;
  _DAT_00647360 = 0;
  DAT_00645264 = 1;
  DAT_00647344 = 1;
  DAT_00647340 = 0;
  DAT_00645224 = 1;
  return;
}

