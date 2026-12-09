/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004010cd thunk_FUN_00474ea0
 * Signature and identifiers may be inferred. Body: 004010cd-004010d1
 * Decompiler message: 
 */

undefined4 thunk_FUN_00474ea0(char *param_1)

{
  int iVar1;
  
  iVar1 = __strcmpi(s_CLASS_EMPTY_004ddb54,param_1);
  if (iVar1 != 0) {
    iVar1 = __strcmpi(s_CLASS_NONE_004ddb44,param_1);
    if (iVar1 != 0) {
      iVar1 = __strcmpi(s_CLASS_RAIN_004ddb34,param_1);
      if (iVar1 == 0) {
        return 0;
      }
      iVar1 = __strcmpi(s_CLASS_SNOW_004ddb24,param_1);
      if (iVar1 == 0) {
        return 1;
      }
      iVar1 = __strcmpi(s_CLASS_SMOKE_004ddb14,param_1);
      if (iVar1 == 0) {
        return 3;
      }
      iVar1 = __strcmpi(s_CLASS_WATERFALL_004ddb00,param_1);
      if (iVar1 == 0) {
        return 9;
      }
      iVar1 = __strcmpi(s_CLASS_BUBBLES1_004ddaec,param_1);
      if (iVar1 == 0) {
        return 5;
      }
      iVar1 = __strcmpi(s_CLASS_TELEPORT_004ddad8,param_1);
      if (iVar1 == 0) {
        return 0xd;
      }
      iVar1 = __strcmpi(s_CLASS_QUAKE_004ddac8,param_1);
      if (iVar1 == 0) {
        return 0xe;
      }
      iVar1 = __strcmpi(s_CLASS_RING_004ddab8,param_1);
      if (iVar1 == 0) {
        return 0xb;
      }
      iVar1 = __strcmpi(s_CLASS_ELECTRICITY_004ddaa0,param_1);
      if (iVar1 == 0) {
        return 10;
      }
      iVar1 = __strcmpi(s_CLASS_SWIETLIK_004dda8c,param_1);
      if (iVar1 == 0) {
        return 0x11;
      }
      iVar1 = __strcmpi(s_CLASS_DENISSMOKE_004dda78,param_1);
      if (iVar1 == 0) {
        return 0x12;
      }
      iVar1 = __strcmpi(s_CLASS_TORCH_004dda68,param_1);
      if (iVar1 == 0) {
        return 0x15;
      }
      iVar1 = __strcmpi(s_CLASS_LAVASPARK_004dda54,param_1);
      if (iVar1 == 0) {
        return 0x16;
      }
      iVar1 = __strcmpi(s_CLASS_FLAMER_004dda44,param_1);
      if (iVar1 == 0) {
        return 0x17;
      }
      iVar1 = __strcmpi(s_CLASS_WIND_004dda34,param_1);
      if (iVar1 == 0) {
        return 0x1d;
      }
      iVar1 = __strcmpi(s_CLASS_LIGHT_004dda24,param_1);
      if (iVar1 == 0) {
        return 0x20;
      }
      iVar1 = __strcmpi(s_CLASS_BOMB_004dda14,param_1);
      if (iVar1 == 0) {
        return 0x1f;
      }
      iVar1 = __strcmpi(s_CLASS_SLIZG_004dda04,param_1);
      if (iVar1 == 0) {
        return 0x21;
      }
      iVar1 = __strcmpi(s_CLASS_SKUTER_004dd9f4,param_1);
      if (iVar1 == 0) {
        return 0x22;
      }
      iVar1 = __strcmpi(s_CLASS_SNOWBOARD_004dd9e0,param_1);
      if (iVar1 == 0) {
        return 0x23;
      }
      iVar1 = __strcmpi(s_CLASS_ALIGATOR_004dd9cc,param_1);
      if (iVar1 == 0) {
        return 0x24;
      }
      iVar1 = __strcmpi(s_CLASS_LASER_004dd9bc,param_1);
      if (iVar1 == 0) {
        return 0x25;
      }
      iVar1 = __strcmpi(s_CLASS_TELEPORTB_004dd9a8,param_1);
      if (iVar1 == 0) {
        return 0x26;
      }
      iVar1 = __strcmpi(s_CLASS_DENISFEET_004dd994,param_1);
      if (iVar1 == 0) {
        return 0x29;
      }
      iVar1 = __strcmpi(s_CLASS_DENISSMK1_004dd980,param_1);
      if (iVar1 == 0) {
        return 0x2a;
      }
      iVar1 = __strcmpi(s_CLASS_DENISSTEAMC_004dd968,param_1);
      if (iVar1 == 0) {
        return 0x2c;
      }
      iVar1 = __strcmpi(s_CLASS_IMPACTSMOKE_004dd950,param_1);
      if (iVar1 == 0) {
        return 0x2e;
      }
      iVar1 = __strcmpi(s_CLASS_GLIDER_004dd940,param_1);
      if (iVar1 == 0) {
        return 0x30;
      }
      thunk_FUN_0042ec60(s_Unknown_particle_class___s_004dd920,param_1);
    }
  }
  return 0xffffffff;
}

