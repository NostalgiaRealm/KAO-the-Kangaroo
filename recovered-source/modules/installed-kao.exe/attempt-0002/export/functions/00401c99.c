/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c99 thunk_FUN_0049a270
 * Signature and identifiers may be inferred. Body: 00401c99-00401c9d
 * Decompiler message: 
 */

char * thunk_FUN_0049a270(char *param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  size_t _Size;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  char *pcVar8;
  
  uVar5 = 0xffffffff;
  pcVar4 = param_1;
  do {
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  _Size = 1;
  if (uVar5 != 0) {
    _Size = uVar5;
  }
  pcVar4 = _malloc(_Size);
  if (pcVar4 == (char *)0x0) {
    thunk_FUN_0042ec60(s__s__i___memory_allocation_error__004deb94,param_3,param_2,uVar5);
  }
  if (DAT_005cce40 != 0) {
    if (DAT_005ccf38 != 0) {
      thunk_FUN_0042ec60(s_Too_many_allocations__increase_M_004deb5c);
    }
    iVar3 = DAT_005ccf38;
    iVar2 = DAT_005ccf38 * 4;
    DAT_005ccf38 = DAT_005ccf38 + 1;
    (&DAT_005ccf20)[iVar2] = pcVar4;
    (&DAT_005ccf24)[iVar3 * 4] = uVar5;
    (&DAT_005ccf28)[iVar3 * 4] = param_2;
    (&DAT_005ccf2c)[iVar3 * 4] = param_3;
    DAT_005cce44 = DAT_005cce44 + uVar5;
    if (DAT_005ccf18 < DAT_005cce44) {
      DAT_005ccf18 = DAT_005cce44;
    }
  }
  uVar5 = 0xffffffff;
  do {
    pcVar7 = param_1;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar7 = param_1 + 1;
    cVar1 = *param_1;
    param_1 = pcVar7;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  pcVar7 = pcVar7 + -uVar5;
  pcVar8 = pcVar4;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar8 = *(undefined4 *)pcVar7;
    pcVar7 = pcVar7 + 4;
    pcVar8 = pcVar8 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar8 = *pcVar7;
    pcVar7 = pcVar7 + 1;
    pcVar8 = pcVar8 + 1;
  }
  return pcVar4;
}

