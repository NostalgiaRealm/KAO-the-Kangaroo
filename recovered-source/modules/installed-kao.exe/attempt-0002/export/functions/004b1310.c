/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b1310 reviewed_ilt_target_004b1310
 * Signature and identifiers may be inferred. Body: 004b1310-004b1388;004b1499-004b14d2
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_004b1310(int *param_1,uint param_2)

{
  int *piVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  undefined *puVar5;
  int iStack_4;
  
  iStack_4 = 0;
  puVar5 = &DAT_00644de0;
  do {
    if (*(uint *)(puVar5 + 0x28) == param_2) {
      uVar3 = 0;
      if (param_2 != 0) {
        piVar1 = param_1;
        do {
          if (*(int *)(((int)puVar5 - (int)param_1) + (int)piVar1) != *piVar1) break;
          uVar3 = uVar3 + 1;
          piVar1 = piVar1 + 1;
        } while (uVar3 < param_2);
      }
      if (uVar3 == param_2) {
        DAT_00647340 = 1;
        switch(iStack_4) {
        case 0:
          iVar4 = 0;
          if (DAT_006473c0 < 1) goto LAB_004b1499;
          puVar5 = &DAT_00645250;
          goto LAB_004b139e;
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
          goto LAB_004b1499;
        case 2:
          if (0x31 < DAT_00645224) goto LAB_004b1499;
          DAT_00645224 = DAT_00645224 + 1;
          break;
        case 3:
          if (0x62 < DAT_00647344) goto LAB_004b1499;
          DAT_00647344 = DAT_00647344 + 1;
          break;
        case 4:
          if (0x62 < DAT_00644f74) goto LAB_004b1499;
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
          goto LAB_004b1499;
        case 7:
          DAT_00578d54 = (uint)(DAT_00578d54 == 0);
          break;
        case 8:
          DAT_00578d4c = (uint)(DAT_00578d4c == 0);
          break;
        default:
          goto LAB_004b1499;
        }
        goto LAB_004b1493;
      }
    }
    puVar5 = puVar5 + 0x2c;
    iStack_4 = iStack_4 + 1;
    if (0x644f6b < (int)puVar5) {
      return 0;
    }
  } while( true );
LAB_004b139e:
  if (*(int *)(puVar5 + 0x14) == 0) {
    *(undefined4 *)(puVar5 + 0x14) = 1;
LAB_004b1493:
    DAT_006473d0 = 1;
LAB_004b1499:
    thunk_FUN_0049e620(DAT_00645228,0,0,0,0,0);
    thunk_FUN_00448530();
    uVar2 = thunk_FUN_004aeca0(0);
    thunk_FUN_00448550();
    thunk_FUN_00448590(uVar2);
    return 1;
  }
  iVar4 = iVar4 + 1;
  puVar5 = puVar5 + 0x110;
  if (DAT_006473c0 <= iVar4) goto LAB_004b1499;
  goto LAB_004b139e;
}

