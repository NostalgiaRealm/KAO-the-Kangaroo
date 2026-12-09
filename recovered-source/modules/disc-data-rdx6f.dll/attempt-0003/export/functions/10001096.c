/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001096 thunk_FUN_10001fa0
 * Signature and identifiers may be inferred. Body: 10001096-1000109a
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10001fa0(LPCSTR param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  LPCSTR pCVar4;
  int unaff_retaddr;
  HDC hdc;
  int iStack_4;
  
  hdc = DAT_100bed40;
  iVar2 = (**(code **)(DAT_100bed40->unused + 0x44))(DAT_100bed40,&iStack_4);
  if (iVar2 == 0) {
    SetBkMode(hdc,1);
    SetTextColor(hdc,0xffff);
    uVar3 = 0xffffffff;
    pCVar4 = param_1;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      cVar1 = *pCVar4;
      pCVar4 = pCVar4 + 1;
    } while (cVar1 != '\0');
    TextOutA(hdc,iStack_4,unaff_retaddr,param_1,~uVar3 - 1);
    (**(code **)(DAT_100bed40->unused + 0x68))(DAT_100bed40,hdc);
  }
  return;
}

