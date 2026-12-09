/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004031a7 thunk_FUN_0049e790
 * Signature and identifiers may be inferred. Body: 004031a7-004031ab
 * Decompiler message: 
 */

int thunk_FUN_0049e790(int param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4,
                      int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  piVar1 = &DAT_005e7d38;
  do {
    if (*piVar1 != 0) {
      iVar3 = iVar3 + 1;
    }
    piVar1 = piVar1 + 0x15;
  } while ((int)piVar1 < 0x5edfa8);
  thunk_FUN_0040b1d0(1,s_Ambient_Sound_is_added__s_Num_al_004df580,&DAT_005cd424 + param_1 * 0x58,
                     iVar3);
  if (DAT_005e3564 == 0) {
    iVar3 = 0;
    piVar1 = &DAT_005e7d38;
    do {
      if (*piVar1 != 0) {
        iVar3 = iVar3 + 1;
      }
      piVar1 = piVar1 + 0x15;
    } while ((int)piVar1 < 0x5edfa8);
    thunk_FUN_0040b1d0(1,s_Sound_is_added__s_Num_allocated___004df554,&DAT_005cd424 + param_1 * 0x58
                       ,iVar3);
    iVar3 = 0;
    piVar1 = &DAT_005e7d38;
    do {
      if (*piVar1 == 0) {
        iVar2 = iVar3 * 0x54;
        *(undefined4 *)(&DAT_005e7d68 + iVar2) = 1;
        *(undefined4 *)(&DAT_005e7d48 + iVar2) = *param_2;
        *(undefined4 *)(&DAT_005e7d4c + iVar2) = param_2[1];
        *(undefined4 *)(&DAT_005e7d50 + iVar2) = param_2[2];
        *(undefined4 *)(&DAT_005e7d54 + iVar2) = *param_3;
        *(undefined4 *)(&DAT_005e7d58 + iVar2) = param_3[1];
        *(undefined4 *)(&DAT_005e7d5c + iVar2) = param_3[2];
        *(undefined4 *)(iVar2 + 0x5e7d6c) = 0;
        (&DAT_005e7d70)[iVar3 * 0x15] = 0xffffffff;
        (&DAT_005e7d38)[iVar3 * 0x15] = 1;
        (&DAT_005e7d78)[iVar3 * 0x15] = param_4;
        (&DAT_005e7d74)[iVar3 * 0x15] = param_1;
        *(undefined4 *)(&DAT_005e7d7c + iVar2) = 0x3f800000;
        *(undefined4 *)(&DAT_005e7d80 + iVar2) = 0x3f800000;
        *(undefined4 *)(&DAT_005e7d84 + iVar2) = 0x3f800000;
        *(undefined4 *)(&DAT_005e7d88 + iVar2) = 0;
        if (param_4 != (undefined4 *)0x0) {
          *param_4 = 1;
        }
        if (param_5 != 0) {
          thunk_FUN_00438660(iVar3,param_1,param_2,param_3);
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

