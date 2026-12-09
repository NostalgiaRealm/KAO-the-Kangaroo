/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00477a10 FUN_00477a10
 * Signature and identifiers may be inferred. Body: 00477a10-004789ac
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00477a10(undefined4 param_1,float *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  float *pfVar4;
  float *pfVar5;
  float afStack_110 [4];
  undefined4 uStack_100;
  float afStack_fc [20];
  undefined4 uStack_ac;
  float *pfStack_a8;
  float *pfStack_a4;
  float *pfStack_a0;
  float *pfStack_9c;
  float *pfStack_98;
  float *local_94;
  float local_80;
  float fStack_7c;
  float local_78;
  float local_74;
  float local_70;
  float local_6c;
  float local_68 [4];
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  undefined4 local_34;
  int local_30;
  float local_2c;
  float local_28;
  int local_20;
  
  DAT_005a95b0 = (undefined1)param_1;
  switch(param_1) {
  case 0:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x477a53;
    iVar3 = thunk_FUN_00479c10();
    return iVar3;
  case 1:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x477a7b;
    iVar3 = thunk_FUN_0047a8c0();
    return iVar3;
  default:
    local_94 = (float *)s_Not_defined_Particle_Class_004ddf5c;
    pfStack_98 = (float *)0x47899c;
    thunk_FUN_0042ec60();
    return -1;
  case 3:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x477aa3;
    iVar3 = thunk_FUN_0047ae20();
    return iVar3;
  case 4:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x477ac8;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x8;
    pfStack_a4 = (float *)thunk_FUN_0047b040;
    pfStack_a8 = (float *)thunk_FUN_0047b1c0;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    *(undefined4 *)(&DAT_0058d62c + iVar3 * 0xe0) = 100;
    *(undefined4 *)(&DAT_0058d638 + iVar3 * 0xe0) = 4;
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,8,1);
    uVar1 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar3 * 0x38] = uVar1;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    return iVar3;
  case 5:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x477b69;
    iVar3 = thunk_FUN_0047bb70();
    return iVar3;
  case 6:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x477b8e;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x1;
    pfStack_a4 = (float *)thunk_FUN_0047bd20;
    pfStack_a8 = (float *)thunk_FUN_0047bdf0;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,1,1);
    local_80 = local_2c;
    fStack_7c = 0.0;
    uVar1 = __ftol();
    *(undefined4 *)(&DAT_0058d62c + iVar3 * 0xe0) = uVar1;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    return iVar3;
  case 7:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x477c5d;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x46;
    pfStack_a4 = (float *)thunk_FUN_0047c200;
    pfStack_a8 = (float *)thunk_FUN_0047c380;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,0x46,0x46);
    *(undefined4 *)(&DAT_0058d62c + iVar3 * 0xe0) = 0x3c;
    uVar1 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar3 * 0x38] = uVar1;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    if (local_20 != 99) {
      local_94 = (float *)0x0;
      pfStack_98 = (float *)0x0;
      pfStack_9c = (float *)0x0;
      pfStack_a0 = (float *)0x0;
      pfStack_a4 = (float *)0x0;
      pfStack_a8 = (float *)DAT_0058d0ec;
      uStack_ac = 0x477ce9;
      thunk_FUN_0049e620();
    }
    return iVar3;
  case 8:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x477d10;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x40;
    pfStack_a4 = (float *)thunk_FUN_0047c800;
    pfStack_a8 = (float *)thunk_FUN_0047c9c0;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,0x40,0x40);
    *(undefined4 *)(&DAT_0058d62c + iVar3 * 0xe0) = 0x19;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    return iVar3;
  case 9:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x477d93;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0xa;
    pfStack_a4 = (float *)thunk_FUN_0047cd00;
    pfStack_a8 = (float *)thunk_FUN_0047ceb0;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,10,0);
    fStack_7c = local_58 - 64.0;
    local_80 = local_68[3];
    local_78 = local_54;
    local_74 = local_50;
    local_70 = local_4c + 256.0;
    *(undefined4 *)(&DAT_0058d638 + iVar3 * 0xe0) = 10;
    local_6c = local_48;
    thunk_FUN_00496c30((&DAT_0058d610)[iVar3 * 0x38],&local_80,&local_74);
    local_94 = &local_50;
    pfStack_98 = local_68 + 3;
    pfStack_9c = &local_80;
    pfStack_a0 = (float *)0x477e92;
    thunk_FUN_00478eb0();
    pfStack_a4 = &local_80;
    pfStack_a0 = (float *)0x3f000000;
    pfStack_a8 = &local_80;
    uStack_ac = 0x477ea6;
    thunk_FUN_00478ef0();
    return iVar3;
  case 10:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x477ed6;
    iVar3 = thunk_FUN_0047e300();
    return iVar3;
  case 0xb:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x477f8e;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x1;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x0;
    pfStack_a4 = (float *)thunk_FUN_0047e670;
    pfStack_a8 = (float *)thunk_FUN_0047e730;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,1,1);
    if (local_30 != 0) {
      local_94 = (float *)0x477fe7;
      uVar1 = thunk_FUN_00499e10();
      (&DAT_0058d640)[iVar3 * 0x38] = uVar1;
    }
    local_74 = local_68[3] - 64.0;
    local_6c = local_54 - 64.0;
    local_70 = local_58;
    pfStack_9c = (float *)(&DAT_0058d610)[iVar3 * 0x38];
    local_80 = local_50 + 64.0;
    fStack_7c = local_4c;
    local_94 = &local_80;
    pfStack_98 = &local_74;
    local_78 = local_48 + 64.0;
    pfStack_a0 = (float *)0x47806b;
    thunk_FUN_00496c30();
    return iVar3;
  case 0xc:
    return 0;
  case 0xd:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x47809b;
    iVar3 = thunk_FUN_0047f400();
    return iVar3;
  case 0xe:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4780c3;
    iVar3 = thunk_FUN_0047fb00();
    return iVar3;
  case 0xf:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4780eb;
    iVar3 = thunk_FUN_00480110();
    return iVar3;
  case 0x10:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x478110;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x10;
    pfStack_a4 = (float *)thunk_FUN_004805b0;
    pfStack_a8 = (float *)thunk_FUN_004806e0;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    *(undefined4 *)(&DAT_0058d638 + iVar3 * 0xe0) = 2;
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,0x10,1);
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    pfStack_a4 = local_68;
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x44000000;
    pfStack_a0 = (float *)0x43000000;
    pfStack_a8 = (float *)DAT_0058d110;
    uStack_ac = 0x47818e;
    uVar1 = thunk_FUN_0049e620();
    *(undefined4 *)(&DAT_0058d644 + iVar3 * 0xe0) = uVar1;
    return iVar3;
  case 0x11:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4781be;
    iVar3 = thunk_FUN_004811c0();
    return iVar3;
  case 0x12:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x4781e3;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0xa;
    pfStack_a4 = (float *)thunk_FUN_004813d0;
    pfStack_a8 = (float *)thunk_FUN_00481850;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    *(undefined4 *)(&DAT_0058d638 + iVar3 * 0xe0) = 3;
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,10,2);
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    return iVar3;
  case 0x13:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x478266;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x2;
    pfStack_a4 = (float *)thunk_FUN_00481c20;
    pfStack_a8 = (float *)thunk_FUN_00481da0;
    local_34 = 0;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,2,1);
    *(undefined4 *)(&DAT_0058d638 + iVar3 * 0xe0) = 2;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    return iVar3;
  case 0x15:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478370;
    iVar3 = thunk_FUN_00482860();
    return iVar3;
  case 0x16:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478398;
    iVar3 = thunk_FUN_004832b0();
    return iVar3;
  case 0x17:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4783c0;
    iVar3 = thunk_FUN_00483be0();
    return iVar3;
  case 0x18:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x477efb;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)local_34;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x0;
    pfStack_a4 = (float *)thunk_FUN_00483f00;
    pfStack_a8 = (float *)thunk_FUN_00484040;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,local_34,local_34);
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x0;
    pfStack_a4 = (float *)0x0;
    pfStack_a8 = (float *)DAT_0058d130;
    uStack_ac = 0x477f67;
    thunk_FUN_0049e620();
    return iVar3;
  case 0x19:
    local_94 = (float *)0x0;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4783e8;
    iVar3 = thunk_FUN_00484820();
    return iVar3;
  case 0x1a:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x47840d;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x1;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x0;
    pfStack_a4 = (float *)thunk_FUN_00484b80;
    pfStack_a8 = (float *)thunk_FUN_00484c10;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    *(undefined4 *)(&DAT_0058d638 + iVar3 * 0xe0) = 0x32;
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,1,1);
    uVar1 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar3 * 0x38] = uVar1;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    return iVar3;
  case 0x1b:
    return -1;
  case 0x1c:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x47849b;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x10;
    pfStack_a4 = (float *)thunk_FUN_00485400;
    pfStack_a8 = (float *)thunk_FUN_00485540;
    local_34 = 100;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,0x10,0x10);
    *(undefined4 *)(&DAT_0058d62c + iVar3 * 0xe0) = 0x5a;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    return iVar3;
  case 0x1d:
    pfStack_98 = &local_50;
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = local_68 + 3;
    pfStack_9c = &local_50;
    pfStack_a0 = (float *)0x478538;
    thunk_FUN_00428020();
    pfStack_a0 = &local_50;
    pfStack_a4 = (float *)0x478542;
    thunk_FUN_00467480();
    fStack_7c = 0.0;
    local_80 = local_28;
    pfStack_98 = &local_50;
    pfStack_9c = &local_50;
    local_94 = (float *)(float)((float10)(uint)local_28 * (float10)0.0025);
    pfStack_a0 = (float *)0x478571;
    thunk_FUN_00478ef0();
    _DAT_0057e5b4 = local_50;
    _DAT_0057e5b8 = local_4c;
    _DAT_0057e5bc = local_48;
    return 0;
  case 0x1e:
    pfVar4 = local_68;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    local_94 = (float *)0x4782f4;
    iVar3 = thunk_FUN_00475990();
    local_94 = (float *)0x0;
    pfStack_98 = (float *)0x0;
    pfStack_9c = (float *)0x0;
    pfStack_a0 = (float *)0x1;
    pfStack_a4 = (float *)thunk_FUN_00485960;
    pfStack_a8 = (float *)thunk_FUN_00485ac0;
    pfVar4 = local_68;
    pfVar5 = afStack_110;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar5 = *pfVar4;
      pfVar4 = pfVar4 + 1;
      pfVar5 = pfVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,1,1);
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar3 * 0x38]);
    return iVar3;
  case 0x1f:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4785be;
    iVar3 = thunk_FUN_00486720();
    return iVar3;
  case 0x20:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x47861a;
    iVar3 = thunk_FUN_00486b20();
    return iVar3;
  case 0x21:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478648;
    iVar3 = thunk_FUN_00487870();
    return iVar3;
  case 0x22:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4786a4;
    iVar3 = thunk_FUN_00488c30();
    return iVar3;
  case 0x23:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4786d2;
    iVar3 = thunk_FUN_0048a850();
    return iVar3;
  case 0x24:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478676;
    iVar3 = thunk_FUN_00489530();
    return iVar3;
  case 0x25:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    break;
  case 0x26:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x47872e;
    iVar3 = thunk_FUN_0048be00();
    return iVar3;
  case 0x27:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x47875c;
    iVar3 = thunk_FUN_0048bb40();
    return iVar3;
  case 0x28:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x47878a;
    iVar3 = thunk_FUN_0048d500();
    return iVar3;
  case 0x29:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4787b8;
    iVar3 = thunk_FUN_0048ddc0();
    return iVar3;
  case 0x2a:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4787e6;
    iVar3 = thunk_FUN_0048caa0();
    return iVar3;
  case 0x2b:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478842;
    iVar3 = thunk_FUN_0048e2d0();
    return iVar3;
  case 0x2c:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478814;
    iVar3 = thunk_FUN_0048e650();
    return iVar3;
  case 0x2d:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478870;
    iVar3 = thunk_FUN_0048eb10();
    return iVar3;
  case 0x2e:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x47889e;
    iVar3 = thunk_FUN_0048f060();
    return iVar3;
  case 0x2f:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4785ec;
    iVar3 = thunk_FUN_0048f8d0();
    return iVar3;
  case 0x30:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4788cc;
    iVar3 = thunk_FUN_0048fba0();
    return iVar3;
  case 0x31:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x4788fa;
    iVar3 = thunk_FUN_004903a0();
    return iVar3;
  case 0x32:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478928;
    iVar3 = thunk_FUN_00490a80();
    return iVar3;
  case 0x33:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478956;
    iVar3 = thunk_FUN_00490f50();
    return iVar3;
  case 0x34:
    local_94 = (float *)param_3;
    pfVar4 = afStack_fc;
    for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
      *pfVar4 = *param_2;
      param_2 = param_2 + 1;
      pfVar4 = pfVar4 + 1;
    }
    uStack_100 = 0x478984;
    iVar3 = thunk_FUN_004914b0();
    return iVar3;
  }
  for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
    *pfVar4 = *param_2;
    param_2 = param_2 + 1;
    pfVar4 = pfVar4 + 1;
  }
  uStack_100 = 0x478700;
  iVar3 = thunk_FUN_0048b550();
  return iVar3;
}

