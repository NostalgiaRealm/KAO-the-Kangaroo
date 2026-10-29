/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004f91 FUN_10004f91
 * Signature and identifiers may be inferred. Body: 10004f91-100050d7
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10004f91(HGLOBAL param_1,int *param_2)

{
  uint uVar1;
  ushort uVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  undefined2 local_8;
  undefined2 uStack_6;
  
  if (param_1 == (HGLOBAL)0x0) {
    uVar3 = 0;
  }
  else {
    piVar4 = GlobalLock(param_1);
    piVar6 = param_2;
    for (iVar5 = 10; iVar5 != 0; iVar5 = iVar5 + -1) {
      *piVar6 = *piVar4;
      piVar4 = piVar4 + 1;
      piVar6 = piVar6 + 1;
    }
    GlobalUnlock(param_1);
    if (*param_2 == 0xc) {
      uVar1 = param_2[1];
      iVar5 = param_2[2];
      *param_2 = 0x28;
      param_2[1] = uVar1 & 0xffff;
      param_2[2] = uVar1 >> 0x10;
      local_8 = (undefined2)iVar5;
      *(undefined2 *)(param_2 + 3) = local_8;
      uStack_6 = (undefined2)((uint)iVar5 >> 0x10);
      *(undefined2 *)((int)param_2 + 0xe) = uStack_6;
      param_2[4] = 0;
      param_2[5] = 0;
      param_2[6] = 0;
      param_2[7] = 0;
      param_2[8] = 0;
      param_2[9] = 0;
    }
    if (*param_2 != 0xc) {
      if (param_2[5] == 0) {
        iVar5 = (uint)*(ushort *)((int)param_2 + 0xe) * param_2[1] + 0x1f;
        param_2[5] = ((int)(iVar5 + (iVar5 >> 0x1f & 0x1fU)) >> 5) * param_2[2] * 4;
      }
      if (param_2[8] == 0) {
        uVar2 = FUN_10004eeb(param_2);
        param_2[8] = (uint)uVar2;
      }
    }
    uVar3 = 1;
  }
  return uVar3;
}

