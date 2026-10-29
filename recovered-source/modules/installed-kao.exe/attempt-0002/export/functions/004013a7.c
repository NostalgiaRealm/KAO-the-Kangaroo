/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004013a7 thunk_FUN_004695f0
 * Signature and identifiers may be inferred. Body: 004013a7-004013ab
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004695f0(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint auStack_10 [3];
  undefined4 uStack_4;
  
  uVar4 = DAT_00565c64;
  DAT_00566028 = DAT_00566b40;
  uVar1 = DAT_00557d3c - DAT_00565a84;
  if ((uVar1 <= DAT_0056621c * 4) && (uVar3 = DAT_0056621c & 0x3fffffff, uVar3 != 0)) {
    if (uVar1 < uVar3) {
      auStack_10[1] = 0;
      auStack_10[0] = uVar3;
    }
    else if (DAT_0056621c * 4 - uVar3 < uVar1) {
      auStack_10[1] = 0;
      auStack_10[0] = uVar3;
    }
  }
  if (DAT_00578d7c == 0) {
    uVar1 = (&DAT_00565d5c)[DAT_00565ffc] * 0xc - 0xc;
    if (DAT_00565c64 == 0) {
      uVar1 = 0xff;
    }
    else if (DAT_00565c64 < uVar1) {
      uVar1 = (uVar1 * 0xff + DAT_00565c64 * -0xff) / uVar1;
    }
    else {
      uVar1 = 0;
    }
    auStack_10[0] = uVar1 & 0xff;
    DAT_00566058 = __ftol();
    if (0 < (int)uVar1) {
      DAT_00566034 = DAT_00578d2c;
      DAT_0056602c = DAT_00578d24;
      DAT_00566030 = DAT_00578d28;
      DAT_00566040 = DAT_00578d08;
      DAT_00566038 = DAT_00578d1c;
      DAT_0056603c._0_2_ = DAT_00578d20;
      DAT_0056604c = DAT_005660ac;
      DAT_00566044 = DAT_005660a4;
      DAT_00566048 = DAT_00578d0c;
      DAT_00566050 = DAT_00578d18;
      DAT_00566054 = DAT_00566b70;
      iVar2 = thunk_FUN_004a09f0(auStack_10,&DAT_00578d24);
      if (iVar2 == 0) {
        thunk_FUN_0045b090(&DAT_00565a40,0);
        auStack_10[2] = DAT_00578d08;
        uStack_4 = 0;
        thunk_FUN_0045ada0(&DAT_00565a40,&DAT_00578d24,DAT_005660a4,(float)DAT_00578d08,DAT_005660ac
                           ,(float)DAT_00578d0c,DAT_00578d18,DAT_00566b70);
      }
      else {
        thunk_FUN_0045b090(&DAT_00565a40,1);
      }
      if ((DAT_00565acc < (&DAT_00565d5c)[DAT_0056594c] + -1) && (DAT_00565fec != 0)) {
        _DAT_00566064 = (float)DAT_00565acc;
        DAT_0056605b = 1;
      }
      else {
        DAT_0056605b = 0;
      }
      if ((DAT_00565fb8 == 0) ||
         (_DAT_00565958 = (DAT_00566a7c - _DAT_004daadc) - DAT_00578d28, _DAT_00565958 <= 0.0)) {
        DAT_0056605a = 0;
        _DAT_00565958 = 0.0;
        DAT_00565a98 = 0;
      }
      else {
        DAT_0056605a = 1;
        DAT_00565a98 = 1;
        DAT_00566060 = _DAT_00565958;
      }
      uVar4 = DAT_00565c64;
      if (((DAT_00635730 == 0) || (DAT_0056622c == 0)) || (DAT_0056608c <= 0.1)) {
        DAT_00566059 = 0;
        if (DAT_00578de0 != 0) {
          thunk_FUN_0042caa0(*(undefined4 *)(DAT_00578de0 + 0x19c));
          uVar4 = DAT_00565c64;
        }
      }
      else {
        DAT_00566059 = 1;
        DAT_0056605c = -((DAT_00578d24 * DAT_00566088 + DAT_00578d2c * _DAT_00566090 + _DAT_00566094
                         ) * DAT_0056608c);
        if (DAT_00578de0 != 0) {
          thunk_FUN_0042ca60(*(undefined4 *)(DAT_00578de0 + 0x19c),DAT_0056605c);
          uVar4 = DAT_00565c64;
        }
      }
    }
  }
  else {
    DAT_00566058 = 0;
  }
  if (DAT_00578d78 == 0) {
    DAT_0056607c._2_1_ = 0;
    return;
  }
  DAT_00566074 = DAT_00578d40;
  DAT_0056606c = DAT_00578d38;
  DAT_00566070 = DAT_00578d3c;
  DAT_00566078 = DAT_00578d30;
  DAT_0056607c._0_2_ = DAT_00578d34;
  if (DAT_00578d7c != 2) {
    if (0x7f < (int)uVar4) {
      uVar4 = 0x80;
    }
    auStack_10[0] = uVar4 & 0xff;
  }
  DAT_0056607c._2_1_ = __ftol();
  DAT_00566068 = DAT_00578d68;
  auStack_10[2] = DAT_00578d68;
  if (DAT_00578d6c <= DAT_00578d68) {
    auStack_10[2] = (DAT_00578d68 - DAT_00578d70) % (DAT_00578d6c - DAT_00578d70) + DAT_00578d70;
  }
  uVar4 = DAT_00578d68 + 1;
  if (DAT_00578d6c <= uVar4) {
    uVar4 = (uVar4 - DAT_00578d70) % (DAT_00578d6c - DAT_00578d70) + DAT_00578d70;
  }
  uStack_4 = 0;
  thunk_FUN_0045ada0(&DAT_00566a50,&DAT_00578d38,0,(float)auStack_10[2],0,(float)uVar4,DAT_00566b40,
                     4);
  return;
}

