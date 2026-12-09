/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402676 reviewed_ilt_target_0043b650
 * Signature and identifiers may be inferred. Body: 00402676-0040267a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_0043b650(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  
  iVar5 = 1;
  for (puVar4 = _DAT_00528cc4; puVar4 != (undefined4 *)0x0; puVar4 = (undefined4 *)*puVar4) {
    reviewed_callback_004b461e(0x4d0b50,iVar5);
    reviewed_callback_004b461e(s_Block_Prev_Next_Gap_Size_Magic_004d0b00);
    reviewed_callback_004b461e(s___________________________________004d0ab0);
    for (piVar3 = puVar4 + 4; piVar3 != (int *)0x0; piVar3 = (int *)piVar3[2]) {
      iVar1 = piVar3[2];
      if (iVar1 == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = ((iVar1 - piVar3[3]) - (int)piVar3) + -0x10;
      }
      iVar2 = *piVar3;
      if (iVar2 == 0x65746173) {
        pcVar7 = s_HEAD_004d0aa4;
      }
      else if (iVar2 == 0x65746172) {
        pcVar7 = s_TAIL_004d0a98;
      }
      else {
        pcVar7 = s_BLOCK_004d0a8c;
        if (iVar2 != 0x65746174) {
          pcVar7 = s_INVALID_004d0a80;
        }
      }
      reviewed_callback_004b461e
                (s_0x_08X_0x_08X_0x_08X_0x_08X__8i___004d0a4c,piVar3,piVar3[1],iVar1,iVar6,piVar3[3]
                 ,pcVar7);
    }
    reviewed_callback_004b461e(s____________________________004d0a28);
    iVar5 = iVar5 + 1;
  }
  return;
}

