/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004015fa thunk_FUN_004b1580
 * Signature and identifiers may be inferred. Body: 004015fa-004015fe
 * Decompiler message: 
 */

undefined4 thunk_FUN_004b1580(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined *puVar7;
  uint uVar8;
  
  iVar1 = thunk_FUN_004a5600(DAT_0064734c);
  if (iVar1 == 0) {
    uVar4 = 0;
  }
  else {
    if (DAT_0064740c == 0) {
      DAT_00645220 = 0;
      DAT_00647348 = -1;
    }
    iVar6 = 0;
    DAT_0064740c = 1;
    iVar1 = DAT_00647348;
    uVar8 = DAT_00645220;
    do {
      if (((iVar6 != iVar1) && (iVar6 != DAT_0064734c)) &&
         (iVar2 = thunk_FUN_004a5600(iVar6), iVar1 = DAT_00647348, uVar8 = DAT_00645220, iVar2 != 0)
         ) {
        (&DAT_00647388)[DAT_00645220] = iVar6;
        uVar8 = DAT_00645220 + 1;
        iVar1 = iVar6;
        DAT_00645220 = uVar8;
        DAT_00647348 = iVar6;
        break;
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < 0xe);
    if (((iVar6 == 0xe) && (-1 < iVar1)) &&
       (iVar1 = thunk_FUN_004a5600(iVar1), uVar8 = DAT_00645220, iVar1 == 0)) {
      DAT_00647348 = -1;
    }
    iVar1 = 0;
    puVar7 = &DAT_00644de0;
    do {
      if (*(uint *)(puVar7 + 0x28) == uVar8) {
        uVar5 = 0;
        if (uVar8 != 0) {
          piVar3 = &DAT_00647388;
          do {
            if (*(int *)(puVar7 + -0x647388 + (int)piVar3) != *piVar3) break;
            uVar5 = uVar5 + 1;
            piVar3 = piVar3 + 1;
          } while (uVar5 < uVar8);
        }
        if (uVar5 == uVar8) {
          DAT_00647340 = 1;
          switch(iVar1) {
          case 0:
            iVar1 = 0;
            if (DAT_006473c0 < 1) goto switchD_004b1692_default;
            puVar7 = &DAT_00645250;
            goto LAB_004b16ae;
          case 1:
            iVar1 = DAT_006473c0 + -1;
            if (0 < iVar1) {
              piVar3 = &DAT_00645264;
              do {
                if (*piVar3 == 0) {
                  *piVar3 = 1;
                  DAT_006473d0 = 1;
                }
                piVar3 = piVar3 + 0x44;
                iVar1 = iVar1 + -1;
              } while (iVar1 != 0);
            }
            goto switchD_004b1692_default;
          case 2:
            if (0x31 < DAT_00645224) goto switchD_004b1692_default;
            DAT_00645224 = DAT_00645224 + 1;
            break;
          case 3:
            if (0x62 < DAT_00647344) goto switchD_004b1692_default;
            DAT_00647344 = DAT_00647344 + 1;
            break;
          case 4:
            if (0x62 < DAT_00644f74) goto switchD_004b1692_default;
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
            goto switchD_004b1692_default;
          case 7:
            DAT_00578d54 = (uint)(DAT_00578d54 == 0);
            break;
          case 8:
            DAT_00578d4c = (uint)(DAT_00578d4c == 0);
            break;
          default:
            goto switchD_004b1692_default;
          }
          goto LAB_004b17a2;
        }
      }
      puVar7 = puVar7 + 0x2c;
      iVar1 = iVar1 + 1;
    } while ((int)puVar7 < 0x644f6c);
    if (uVar8 < 10) {
      return 1;
    }
LAB_004b17da:
    uVar4 = 1;
  }
  DAT_0064740c = 0;
  DAT_00645220 = 0;
  DAT_00647348 = 0xffffffff;
  return uVar4;
LAB_004b16ae:
  if (*(int *)(puVar7 + 0x14) != 0) goto code_r0x004b16b5;
  *(undefined4 *)(puVar7 + 0x14) = 1;
LAB_004b17a2:
  DAT_006473d0 = 1;
switchD_004b1692_default:
  thunk_FUN_0049e620(DAT_00645228,0,0,0,0,0);
  thunk_FUN_00448530();
  uVar4 = thunk_FUN_004aeca0(0);
  thunk_FUN_00448550();
  thunk_FUN_00448590(uVar4);
  goto LAB_004b17da;
code_r0x004b16b5:
  iVar1 = iVar1 + 1;
  puVar7 = puVar7 + 0x110;
  if (DAT_006473c0 <= iVar1) goto switchD_004b1692_default;
  goto LAB_004b16ae;
}

