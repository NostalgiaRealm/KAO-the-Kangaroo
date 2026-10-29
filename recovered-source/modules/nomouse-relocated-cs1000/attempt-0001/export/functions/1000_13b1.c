/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:13b1 FUN_1000_13b1
 * Signature and identifiers may be inferred. Body: 1000:13b1-1000:13e8
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_13b1(void)

{
  char *pcVar1;
  char *pcVar2;
  undefined4 *puVar3;
  int iVar4;
  int unaff_SI;
  char *pcVar5;
  char *pcVar6;
  undefined4 *puVar7;
  undefined2 uVar8;
  undefined2 unaff_DS;
  bool bVar9;
  
  puVar3 = (undefined4 *)*(undefined4 *)(unaff_SI + 0x121b);
  pcVar6 = (char *)0x13e9;
  iVar4 = 8;
  pcVar5 = (char *)((int)(undefined4 *)puVar3 + 10);
  bVar9 = pcVar5 == (char *)0x0;
  do {
    if (iVar4 == 0) break;
    iVar4 = iVar4 + -1;
    pcVar2 = pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
    bVar9 = *pcVar1 == *pcVar2;
  } while (bVar9);
  uVar8 = (undefined2)((ulong)*puVar3 >> 0x10);
  puVar7 = (undefined4 *)(undefined4 *)*puVar3;
  if (bVar9) {
    while (*(int *)(puVar7 + 1) != -0x3800) {
      puVar3 = puVar7;
      puVar7 = (undefined4 *)(undefined4 *)*puVar3;
      uVar8 = (undefined2)((ulong)*puVar3 >> 0x10);
    }
    *(undefined2 *)(unaff_SI + 0x121b) = puVar7;
    *(undefined2 *)(unaff_SI + 0x121d) = uVar8;
  }
  return;
}

