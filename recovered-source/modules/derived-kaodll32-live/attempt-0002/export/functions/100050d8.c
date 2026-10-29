/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100050d8 FUN_100050d8
 * Signature and identifiers may be inferred. Body: 100050d8-10005194;1000519a-10005226;1000522c-100053b8
 * Decompiler message: 
 */

HGLOBAL __cdecl FUN_100050d8(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  ushort uVar4;
  UINT UVar5;
  LPVOID lpBuffer;
  int iVar6;
  int *piVar7;
  int *piVar8;
  undefined4 local_68;
  uint local_5c [2];
  int local_52;
  int local_4c;
  uint local_48;
  undefined4 local_44;
  uint local_40;
  HGLOBAL local_3c;
  LONG local_38;
  int *local_34;
  int local_30 [3];
  undefined2 local_24;
  ushort local_22;
  undefined4 local_20;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  uint local_10;
  uint local_c;
  uint local_8;
  
  local_3c = (HGLOBAL)0x0;
  if (param_1 == -1) {
    local_3c = (HGLOBAL)0x0;
  }
  else {
    local_38 = _llseek(param_1,0,1);
    UVar5 = _lread(param_1,local_5c,0xe);
    if (UVar5 == 0xe) {
      if ((local_5c[0] & 0xffff) != 0x4d42) {
        local_52 = 0;
        _llseek(param_1,local_38,0);
      }
      UVar5 = _lread(param_1,local_30,0x28);
      if (UVar5 == 0x28) {
        uVar4 = FUN_10004eeb(local_30);
        iVar3 = local_30[0];
        local_8 = CONCAT22(local_8._2_2_,uVar4);
        if (local_30[0] == 0xc) {
          local_4c = local_30[0];
          local_48 = local_30[1];
          local_44 = local_30[2];
          uVar2 = local_44;
          local_30[0] = 0x28;
          uVar1 = (uint)local_30[1] >> 0x10;
          local_44._0_2_ = (undefined2)local_30[2];
          local_24 = (undefined2)local_44;
          local_44._2_2_ = (ushort)((uint)local_30[2] >> 0x10);
          local_22 = local_44._2_2_;
          local_20 = 0;
          local_1c = 0;
          local_18 = 0;
          local_14 = 0;
          local_10 = (uint)uVar4;
          local_c = (uint)uVar4;
          local_44 = uVar2;
          local_30[1] = local_30[1] & 0xffff;
          local_30[2] = uVar1;
          _llseek(param_1,-0x1c,1);
        }
        else if (local_30[0] != 0x28) {
          return (HGLOBAL)0x0;
        }
        if (local_1c == 0) {
          local_1c = (((uint)local_22 * local_30[1] + 0x1f & 0xffffffe0) >> 3) * local_30[2];
        }
        if (local_10 == 0) {
          uVar4 = FUN_10004eeb(local_30);
          local_10 = (uint)uVar4;
        }
        local_3c = GlobalAlloc(2,(local_8 & 0xffff) * 4 + local_30[0]);
        if (local_3c == (HGLOBAL)0x0) {
          local_3c = (HGLOBAL)0x0;
        }
        else {
          local_34 = GlobalLock(local_3c);
          piVar7 = local_30;
          piVar8 = local_34;
          for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
            *piVar8 = *piVar7;
            piVar7 = piVar7 + 1;
            piVar8 = piVar8 + 1;
          }
          if ((local_8 & 0xffff) != 0) {
            lpBuffer = (LPVOID)(local_30[0] + (int)local_34);
            if (iVar3 == 0xc) {
              _lread(param_1,lpBuffer,(local_8 & 0xffff) * 3);
              local_40 = local_8 & 0xffff;
              while (local_40 = local_40 - 1, -1 < (int)local_40) {
                local_68._0_2_ =
                     CONCAT11(*(undefined1 *)(local_40 * 3 + 1 + (int)lpBuffer),
                              *(undefined1 *)(local_40 * 3 + (int)lpBuffer));
                local_68 = (uint)CONCAT12(*(undefined1 *)(local_40 * 3 + 2 + (int)lpBuffer),
                                          (undefined2)local_68);
                *(uint *)((int)lpBuffer + local_40 * 4) = local_68;
              }
            }
            else {
              _lread(param_1,lpBuffer,(local_8 & 0xffff) << 2);
            }
          }
          if (local_52 != 0) {
            _llseek(param_1,local_52 + local_38,0);
          }
          GlobalUnlock(local_3c);
        }
      }
      else {
        local_3c = (HGLOBAL)0x0;
      }
    }
    else {
      local_3c = (HGLOBAL)0x0;
    }
  }
  return local_3c;
}

