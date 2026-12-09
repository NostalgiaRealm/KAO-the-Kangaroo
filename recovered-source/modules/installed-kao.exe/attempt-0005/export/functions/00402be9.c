/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402be9 reviewed_ilt_target_00405990
 * Signature and identifiers may be inferred. Body: 00402be9-00402bed
 * Decompiler message: 
 */

void reviewed_ilt_target_00405990(void)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = 0;
  if (DAT_00635798 != 0) {
    iVar3 = 0;
    do {
      iVar1 = DAT_00635794;
      *(undefined4 *)(DAT_00635794 + 100 + iVar3) = 0;
      puVar2 = (uint *)(iVar1 + iVar3);
      iVar3 = iVar3 + 0x200;
      uVar4 = uVar4 + 1;
      *puVar2 = *puVar2 & 0xffffffbf;
    } while (uVar4 < DAT_00635798);
  }
  return;
}

