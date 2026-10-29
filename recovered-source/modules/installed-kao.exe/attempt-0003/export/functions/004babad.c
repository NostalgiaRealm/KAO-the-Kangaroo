/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004babad FUN_004babad
 * Signature and identifiers may be inferred. Body: 004babad-004baca7
 * Decompiler message: 
 */

int FUN_004babad(int param_1)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  
  iVar3 = *(int *)(param_1 + 0x10);
  iVar8 = 0;
  for (iVar4 = *(int *)(param_1 + 8); -1 < iVar4; iVar4 = iVar4 << 1) {
    iVar8 = iVar8 + 1;
  }
  iVar7 = 0x3f;
  iVar4 = iVar8 * 0x204 + 0x144 + iVar3;
  iVar5 = iVar4;
  do {
    *(int *)(iVar5 + 8) = iVar5;
    *(int *)(iVar5 + 4) = iVar5;
    iVar5 = iVar5 + 8;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  piVar9 = (int *)(iVar8 * 0x8000 + *(int *)(param_1 + 0xc));
  iVar7 = CallDLL(piVar9,0x8000,0x1000,4);
  if (iVar7 == 0) {
    iVar8 = -1;
  }
  else {
    if (piVar9 <= piVar9 + 0x1c00) {
      piVar6 = piVar9 + 4;
      do {
        piVar6[-2] = -1;
        piVar6[0x3fb] = -1;
        piVar6[-1] = 0xff0;
        *piVar6 = (int)(piVar6 + 0x3ff);
        piVar6[1] = (int)(piVar6 + -0x401);
        piVar6[0x3fa] = 0xff0;
        piVar1 = piVar6 + 0x3fc;
        piVar6 = piVar6 + 0x400;
      } while (piVar1 <= piVar9 + 0x1c00);
    }
    *(int **)(iVar4 + 0x1fc) = piVar9 + 3;
    piVar9[5] = iVar4 + 0x1f8;
    *(int **)(iVar4 + 0x200) = piVar9 + 0x1c03;
    piVar9[0x1c04] = iVar4 + 0x1f8;
    *(undefined4 *)(iVar3 + 0x44 + iVar8 * 4) = 0;
    *(undefined4 *)(iVar3 + 0xc4 + iVar8 * 4) = 1;
    cVar2 = *(char *)(iVar3 + 0x43);
    *(char *)(iVar3 + 0x43) = cVar2 + '\x01';
    if (cVar2 == '\0') {
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | 1;
    }
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & ~(0x80000000U >> ((byte)iVar8 & 0x1f));
  }
  return iVar8;
}

