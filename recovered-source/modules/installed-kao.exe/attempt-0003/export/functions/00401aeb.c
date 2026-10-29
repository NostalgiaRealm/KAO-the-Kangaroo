/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401aeb thunk_FUN_00475a20
 * Signature and identifiers may be inferred. Body: 00401aeb-00401aef
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00475a20(void)

{
  float *pfVar1;
  float *pfVar2;
  int iVar3;
  undefined4 *puVar4;
  float10 fVar5;
  int iStack_4;
  
  _DAT_0057e5a8 = 0;
  _DAT_0057e5b4 = 0;
  _DAT_0057e5ac = 0;
  _DAT_0057e5b8 = 0;
  _DAT_0057e5b0 = 0;
  _DAT_0057e5bc = 0;
  puVar4 = &DAT_0058d0d0;
  for (iVar3 = 0x36; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0xffffffff;
    puVar4 = puVar4 + 1;
  }
  puVar4 = &DAT_005aafa4;
  for (iVar3 = 0x36; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0xffffffff;
    puVar4 = puVar4 + 1;
  }
  puVar4 = &DAT_0058cbf4;
  for (iVar3 = 0x36; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0xffffffff;
    puVar4 = puVar4 + 1;
  }
  DAT_004dc868 = 0xffffffff;
  DAT_004dc86c = 0xffffffff;
  DAT_004dc858 = 0xffffffff;
  DAT_004dc878 = 0xffffffff;
  DAT_004dc85c = 0xffffffff;
  DAT_004dc87c = 0xffffffff;
  puVar4 = &DAT_0058d610;
  do {
    puVar4[0xc] = 0xffffffff;
    *puVar4 = 0xffffffff;
    puVar4 = puVar4 + 0x38;
  } while ((int)puVar4 < 0x5a9610);
  iStack_4 = 0;
  pfVar1 = (float *)&DAT_0058abe8;
  do {
    fVar5 = (float10)iStack_4;
    pfVar2 = pfVar1 + 1;
    iStack_4 = iStack_4 + 1;
    fVar5 = (float10)fcos(fVar5 * (float10)0.0030664062500000006);
    *pfVar1 = (float)fVar5;
    pfVar1 = pfVar2;
  } while ((int)pfVar2 < 0x58cbe8);
  DAT_005ab27c = 0;
  thunk_FUN_00492d00();
  return;
}

