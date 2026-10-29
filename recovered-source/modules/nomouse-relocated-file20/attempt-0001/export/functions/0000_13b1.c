/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:13b1 FUN_0000_13b1
 * Signature and identifiers may be inferred. Body: 0000:13b1-0000:13e8
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_13b1(void)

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
  
  puVar3 = *(undefined4 **)((undefined *)&DAT_0000_121b + unaff_SI);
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
    *(undefined4 **)((undefined *)&DAT_0000_121b + unaff_SI) = puVar7;
    *(undefined2 *)((undefined *)&DAT_0000_121d + unaff_SI) = uVar8;
  }
  return;
}

