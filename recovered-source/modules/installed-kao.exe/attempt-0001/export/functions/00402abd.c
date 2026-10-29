/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402abd thunk_FUN_0049db40
 * Signature and identifiers may be inferred. Body: 00402abd-00402ac1
 * Decompiler message: 
 */

undefined4 thunk_FUN_0049db40(int param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  undefined4 unaff_EBP;
  undefined4 *puVar5;
  int unaff_retaddr;
  
  piVar2 = DAT_005e3560;
  if (DAT_005e3564 != 0) {
    return 0;
  }
  puVar5 = (undefined4 *)0x0;
  piVar3 = &DAT_005ccfa0;
  do {
    if (*piVar3 == 0) {
      puVar1 = &DAT_005ccf98 + (int)puVar5 * 9;
      (&DAT_005ccfa0)[(int)puVar5 * 9] = 1;
      iVar4 = (**(code **)(*piVar2 + 0x14))(piVar2,(&DAT_005cd418)[param_1 * 0x16],puVar1);
      if (iVar4 != 0) {
        thunk_FUN_0042ec60(s_Cant_duplicate_sbuffer___004df268);
      }
      if (DAT_005e3564 == 0) {
        iVar4 = (**(code **)(*(int *)*puVar1 + 0x30))
                          ((int *)*puVar1,0,0,(&DAT_005cd41c)[param_1 * 0x16]);
        if (iVar4 != 0) {
          thunk_FUN_0042ec60(s_Cant_play_sbuffer___004df134);
        }
      }
      if (unaff_retaddr != 0) {
        (**(code **)(*(int *)*puVar1 + 0x34))
                  ((int *)*puVar1,((DAT_005e3568 & 3) * 0x200 + DAT_005e3568 % 0x14) * 4);
        DAT_005e3568 = DAT_005e3568 + 1;
      }
      *(undefined4 *)(&DAT_005ccfac + (int)puVar5 * 0x24) = 0;
      (&DAT_005ccfa4)[(int)puVar5 * 9] = 0;
      (&DAT_005ccfa8)[(int)puVar5 * 9] = 0x3f800000;
      (&DAT_005ccf9c)[(int)puVar5 * 9] = 1;
      (&DAT_005ccfb4)[(int)puVar5 * 9] = puVar5;
      (&DAT_005ccfb0)[(int)puVar5 * 9] = param_1;
      *puVar5 = 1;
      return unaff_EBP;
    }
    piVar3 = piVar3 + 9;
    puVar5 = (undefined4 *)((int)puVar5 + 1);
  } while ((int)piVar3 < 0x5cd420);
  return 0xffffffff;
}

