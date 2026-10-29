/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b1110 reviewed_ilt_target_004b1110
 * Signature and identifiers may be inferred. Body: 004b1110-004b1130;004b1241-004b1275
 * Decompiler message: 
 */

void reviewed_ilt_target_004b1110(undefined4 param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined *puVar3;
  int iVar4;
  
  DAT_00647340 = 1;
  switch(param_1) {
  case 0:
    iVar4 = 0;
    if (0 < DAT_006473c0) {
      puVar3 = &DAT_00645250;
      do {
        if (*(int *)(puVar3 + 0x14) == 0) {
          *(undefined4 *)(puVar3 + 0x14) = 1;
          goto LAB_004b123b;
        }
        iVar4 = iVar4 + 1;
        puVar3 = puVar3 + 0x110;
      } while (iVar4 < DAT_006473c0);
    }
    goto LAB_004b1241;
  case 1:
    iVar4 = DAT_006473c0 + -1;
    if (0 < iVar4) {
      piVar1 = &DAT_00645264;
      do {
        if (*piVar1 == 0) {
          *piVar1 = 1;
          DAT_006473d0 = 1;
        }
        piVar1 = piVar1 + 0x44;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    goto LAB_004b1241;
  case 2:
    if (0x31 < DAT_00645224) goto LAB_004b1241;
    DAT_00645224 = DAT_00645224 + 1;
    break;
  case 3:
    if (0x62 < DAT_00647344) goto LAB_004b1241;
    DAT_00647344 = DAT_00647344 + 1;
    break;
  case 4:
    if (0x62 < DAT_00644f74) goto LAB_004b1241;
    DAT_00644f74 = DAT_00644f74 + 1;
    break;
  case 5:
    DAT_00578d58 = (uint)(DAT_00578d58 == 0);
    break;
  case 6:
    DAT_00578d50 = (uint)(DAT_00578d50 == 0);
    DAT_006473d0 = 1;
    if ((DAT_00578d50 != 0) && (DAT_00647344 == 0)) {
      DAT_00647344 = 1;
    }
    goto LAB_004b1241;
  case 7:
    DAT_00578d54 = (uint)(DAT_00578d54 == 0);
    break;
  case 8:
    DAT_00578d4c = (uint)(DAT_00578d4c == 0);
    break;
  default:
    goto LAB_004b1241;
  }
LAB_004b123b:
  DAT_006473d0 = 1;
LAB_004b1241:
  thunk_FUN_0049e620(DAT_00645228,0,0,0,0,0);
  thunk_FUN_00448530();
  uVar2 = thunk_FUN_004aeca0(0);
  thunk_FUN_00448550();
  thunk_FUN_00448590(uVar2);
  return;
}

