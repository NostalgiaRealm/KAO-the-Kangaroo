/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004016e0 thunk_FUN_0049e620
 * Signature and identifiers may be inferred. Body: 004016e0-004016e4
 * Decompiler message: 
 */

int thunk_FUN_0049e620(undefined4 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4,
                      undefined4 *param_5,int param_6)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  if (DAT_005e3564 == 0) {
    iVar3 = 0;
    piVar1 = &DAT_005e7d38;
    do {
      if (*piVar1 == 0) {
        if (param_2 == (undefined4 *)0x0) {
          *(undefined4 *)(&DAT_005e7d68 + iVar3 * 0x54) = 2;
        }
        else {
          iVar2 = iVar3 * 0x54;
          *(undefined4 *)(&DAT_005e7d68 + iVar2) = 4;
          (&DAT_005e7d3c)[iVar3 * 0x15] = *param_2;
          *(undefined4 *)(&DAT_005e7d40 + iVar2) = param_2[1];
          *(undefined4 *)(&DAT_005e7d44 + iVar2) = param_2[2];
        }
        iVar2 = iVar3 * 0x54;
        *(undefined4 *)(iVar2 + 0x5e7d6c) = 0;
        (&DAT_005e7d70)[iVar3 * 0x15] = 0xffffffff;
        *(undefined4 *)(&DAT_005e7d60 + iVar2) = param_3;
        *(undefined4 *)(&DAT_005e7d64 + iVar2) = param_4;
        (&DAT_005e7d38)[iVar3 * 0x15] = 1;
        (&DAT_005e7d78)[iVar3 * 0x15] = param_5;
        (&DAT_005e7d74)[iVar3 * 0x15] = param_1;
        *(undefined4 *)(&DAT_005e7d7c + iVar2) = 0x3f800000;
        *(undefined4 *)(&DAT_005e7d80 + iVar2) = 0x3f800000;
        *(undefined4 *)(&DAT_005e7d84 + iVar2) = 0x3f800000;
        *(undefined4 *)(&DAT_005e7d88 + iVar2) = 0;
        if (param_5 != (undefined4 *)0x0) {
          *param_5 = 1;
        }
        if (param_6 != 0) {
          thunk_FUN_00438810(iVar3,param_1,param_2,param_3,param_4);
        }
        return iVar3;
      }
      piVar1 = piVar1 + 0x15;
      iVar3 = iVar3 + 1;
    } while ((int)piVar1 < 0x5edfa8);
    thunk_FUN_0042ec60(s_Too_many_sound_emiters___004df534);
  }
  return 0;
}

