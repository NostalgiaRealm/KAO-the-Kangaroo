/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f2c thunk_FUN_00496d80
 * Signature and identifiers may be inferred. Body: 00402f2c-00402f30
 * Decompiler message: 
 */

void thunk_FUN_00496d80(void)

{
  uint uVar1;
  int *piVar2;
  undefined *puVar3;
  
  uVar1 = 0;
  if (DAT_005c8bd8 != 0) {
    piVar2 = &DAT_005b4c24;
    do {
      if (*piVar2 == 0) {
        thunk_FUN_00496b10(uVar1);
      }
      uVar1 = uVar1 + 1;
      piVar2 = piVar2 + 0x14;
    } while (uVar1 < DAT_005c8bd8);
  }
  uVar1 = 0;
  DAT_005c8bd8 = 0;
  if (DAT_005c8be8 != 0) {
    puVar3 = &DAT_005b45d8;
    do {
      thunk_FUN_00415940(puVar3);
      uVar1 = uVar1 + 1;
      puVar3 = puVar3 + 0xc0;
    } while (uVar1 < DAT_005c8be8);
  }
  DAT_005c8be8 = 0;
  if (DAT_005c8bdc != 0) {
    thunk_FUN_0049a740(DAT_005c8bdc,0x99,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
    DAT_005c8bdc = 0;
    DAT_005c8be0 = 0;
    DAT_005c8be4 = 0;
  }
  return;
}

