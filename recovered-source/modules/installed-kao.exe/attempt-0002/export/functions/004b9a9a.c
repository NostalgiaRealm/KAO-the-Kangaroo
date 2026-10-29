/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b9a9a FUN_004b9a9a
 * Signature and identifiers may be inferred. Body: 004b9a9a-004b9c44
 * Decompiler message: 
 */

void FUN_004b9a9a(void)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  byte *pbVar6;
  byte *pbVar7;
  int iVar8;
  uint uVar9;
  undefined1 local_44 [46];
  short sStack_16;
  int *piStack_14;
  
  puVar3 = _malloc(0x100);
  if (puVar3 == (undefined4 *)0x0) {
    __amsg_exit(0x1b);
  }
  DAT_006495dc = 0x20;
  DAT_006494a0 = puVar3;
  for (; puVar3 < DAT_006494a0 + 0x40; puVar3 = puVar3 + 2) {
    *(undefined1 *)(puVar3 + 1) = 0;
    *puVar3 = 0xffffffff;
    *(undefined1 *)((int)puVar3 + 5) = 10;
  }
  CallDLL(local_44);
  if ((sStack_16 != 0) && (piStack_14 != (int *)0x0)) {
    iVar8 = *piStack_14;
    pbVar7 = (byte *)(piStack_14 + 1);
    pbVar6 = pbVar7 + iVar8;
    if (0x7ff < iVar8) {
      iVar8 = 0x800;
    }
    iVar5 = iVar8;
    if (DAT_006495dc < iVar8) {
      puVar3 = &DAT_006494a4;
      do {
        puVar4 = _malloc(0x100);
        iVar5 = DAT_006495dc;
        if (puVar4 == (undefined4 *)0x0) break;
        DAT_006495dc = DAT_006495dc + 0x20;
        *puVar3 = puVar4;
        puVar2 = puVar4;
        for (; puVar4 < puVar2 + 0x40; puVar4 = puVar4 + 2) {
          *(undefined1 *)(puVar4 + 1) = 0;
          *puVar4 = 0xffffffff;
          *(undefined1 *)((int)puVar4 + 5) = 10;
          puVar2 = (undefined4 *)*puVar3;
        }
        puVar3 = puVar3 + 1;
        iVar5 = iVar8;
      } while (DAT_006495dc < iVar8);
    }
    uVar9 = 0;
    if (0 < iVar5) {
      do {
        if (((*(int *)pbVar6 != -1) && ((*pbVar7 & 1) != 0)) &&
           (((*pbVar7 & 8) != 0 || (iVar8 = CallDLL(*(int *)pbVar6), iVar8 != 0)))) {
          puVar3 = (undefined4 *)((int)(&DAT_006494a0)[(int)uVar9 >> 5] + (uVar9 & 0x1f) * 8);
          *puVar3 = *(undefined4 *)pbVar6;
          *(byte *)(puVar3 + 1) = *pbVar7;
        }
        uVar9 = uVar9 + 1;
        pbVar7 = pbVar7 + 1;
        pbVar6 = pbVar6 + 4;
      } while ((int)uVar9 < iVar5);
    }
  }
  iVar8 = 0;
  do {
    piVar1 = DAT_006494a0 + iVar8 * 2;
    if (DAT_006494a0[iVar8 * 2] == -1) {
      *(undefined1 *)(piVar1 + 1) = 0x81;
      if (iVar8 == 0) {
        iVar5 = -10;
      }
      else {
        iVar5 = -0xb - (uint)(iVar8 != 1);
      }
      iVar5 = CallDLL(iVar5);
      if ((iVar5 != -1) && (uVar9 = CallDLL(iVar5), uVar9 != 0)) {
        *piVar1 = iVar5;
        if ((uVar9 & 0xff) != 2) {
          if ((uVar9 & 0xff) == 3) {
            *(byte *)(piVar1 + 1) = *(byte *)(piVar1 + 1) | 8;
          }
          goto LAB_004b9c2b;
        }
      }
      *(byte *)(piVar1 + 1) = *(byte *)(piVar1 + 1) | 0x40;
    }
    else {
      *(byte *)(piVar1 + 1) = *(byte *)(piVar1 + 1) | 0x80;
    }
LAB_004b9c2b:
    iVar8 = iVar8 + 1;
    if (2 < iVar8) {
      CallDLL(DAT_006495dc);
      return;
    }
  } while( true );
}

