/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0042df70 reviewed_ilt_target_0042df70
 * Signature and identifiers may be inferred. Body: 0042df70-0042dfa0
 * Decompiler message: 
 */

void reviewed_ilt_target_0042df70(undefined4 *param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 4;
  puVar2 = param_1;
  do {
    puVar1 = (undefined4 *)((param_2 - (int)param_1) + (int)puVar2);
    iVar3 = iVar3 + -1;
    *puVar2 = *puVar1;
    puVar2[1] = puVar1[1];
    puVar2[2] = puVar1[2];
    puVar2 = puVar2 + 4;
  } while (iVar3 != 0);
  return;
}

