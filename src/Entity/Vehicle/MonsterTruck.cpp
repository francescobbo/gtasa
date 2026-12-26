// 0x6fc670-0x6fdac5: CPlaceable family overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "MonsterTruck.h"
#include "ColData.h"
#include "ColDisk.h"
#include "CollisionTests.h"
#include "ColModel.h"
#include "MemoryMgr.h"
#include "Vehicle.h"

float fWheelExtensionRate = 0.1f; // 0x94b3a8
float gMonsterWheelPushForce = -0.05f; // 0x94b3e0 (name from use)
float gMonsterWheelDamageScale = 0.05f; // 0x94b3e4 (name from use: the factor of the damage a wheel contact below 0.5 compression does to the other vehicle, 0x6fd3de)

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_MonsterTruck = 0.0004f; // 0x94b3b8 (this unit's copy of a header constant, 0.0004 (header and original name unknown))
// 0x89c790 target: ??__EgGameAccelerationConstX10_MonsterTruck@@YAXXZ
float gGameAccelerationConstX10_MonsterTruck = gGameAccelerationConst_MonsterTruck * 10.0; // 0xcb9180 (this unit's copy: base * 10)
// static: nothing else writes it, so the compiler reads it once before the loop of 0x6fcd50
static bool gMonsterClampCompression = true; // 0x94b3dc (name from use)

// 0x6fc670
bool CMonsterTruck::SetUpWheelColModel(CColModel* colModel) { return false; }

// 0x6fc680
bool CMonsterTruck::BurstTyre(unsigned char a0, bool a1) { return false; }

// 0x6fc690
void CMonsterTruck::ResetSuspension() {
    CAutomobile::ResetSuspension();
    m_wheelPosition[0] = m_aSuspensionLineLength[0];
    field_988 = 1.0f;
    m_wheelPosition[1] = m_aSuspensionLineLength[1];
    field_98c = 1.0f;
    m_wheelPosition[2] = m_aSuspensionLineLength[2];
    field_990 = 1.0f;
    m_wheelPosition[3] = m_aSuspensionLineLength[3];
    field_994 = 1.0f;
}

// 0x6fc6f0
void CMonsterTruck::ExtendSuspension() {
    m_wheelPosition[0] = (m_wheelPosition[0] - field_998 * fWheelExtensionRate * gTimeStep);
    if (!((m_wheelPosition[0] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[0])) {
        if (m_wheelPosition[0] > m_aSuspensionSpringLength[0]) {
            m_wheelPosition[0] = m_aSuspensionSpringLength[0];
            m_fWheelsSuspensionCompression[0] = 1.0f;
            m_wheelPosition[1] = (m_wheelPosition[1] - field_998 * fWheelExtensionRate * gTimeStep);
            if (!((m_wheelPosition[1] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[1])) {
                if (m_wheelPosition[1] > m_aSuspensionSpringLength[1]) {
                    m_wheelPosition[1] = m_aSuspensionSpringLength[1];
                    m_fWheelsSuspensionCompression[1] = 1.0f;
                    m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
                    if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
                        if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
                            m_wheelPosition[2] = m_aSuspensionSpringLength[2];
                            m_fWheelsSuspensionCompression[2] = 1.0f;
                            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                                m_wheelPosition[3] = m_aSuspensionLineLength[3];
                            } else {
                                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                                }
                            }
                            m_fWheelsSuspensionCompression[3] = 1.0f;
                            return;
                        } else {
                            m_fWheelsSuspensionCompression[2] = 1.0f;
                            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                                m_wheelPosition[3] = m_aSuspensionLineLength[3];
                            } else {
                                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                                }
                            }
                            m_fWheelsSuspensionCompression[3] = 1.0f;
                            return;
                        }
                    }
                    m_wheelPosition[2] = m_aSuspensionLineLength[2];
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                } else {
                    m_fWheelsSuspensionCompression[1] = 1.0f;
                    m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
                    if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
                        if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
                            m_wheelPosition[2] = m_aSuspensionSpringLength[2];
                            m_fWheelsSuspensionCompression[2] = 1.0f;
                            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                                m_wheelPosition[3] = m_aSuspensionLineLength[3];
                            } else {
                                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                                }
                            }
                            m_fWheelsSuspensionCompression[3] = 1.0f;
                            return;
                        } else {
                            m_fWheelsSuspensionCompression[2] = 1.0f;
                            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                                m_wheelPosition[3] = m_aSuspensionLineLength[3];
                            } else {
                                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                                }
                            }
                            m_fWheelsSuspensionCompression[3] = 1.0f;
                            return;
                        }
                    }
                    m_wheelPosition[2] = m_aSuspensionLineLength[2];
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                }
            }
            m_wheelPosition[1] = m_aSuspensionLineLength[1];
            m_fWheelsSuspensionCompression[1] = 1.0f;
            m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
            if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
                if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
                    m_wheelPosition[2] = m_aSuspensionSpringLength[2];
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                } else {
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                }
            }
            m_wheelPosition[2] = m_aSuspensionLineLength[2];
            m_fWheelsSuspensionCompression[2] = 1.0f;
            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                m_wheelPosition[3] = m_aSuspensionLineLength[3];
            } else {
                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                }
            }
            m_fWheelsSuspensionCompression[3] = 1.0f;
            return;
        } else {
            m_fWheelsSuspensionCompression[0] = 1.0f;
            m_wheelPosition[1] = (m_wheelPosition[1] - field_998 * fWheelExtensionRate * gTimeStep);
            if (!((m_wheelPosition[1] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[1])) {
                if (m_wheelPosition[1] > m_aSuspensionSpringLength[1]) {
                    m_wheelPosition[1] = m_aSuspensionSpringLength[1];
                    m_fWheelsSuspensionCompression[1] = 1.0f;
                    m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
                    if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
                        if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
                            m_wheelPosition[2] = m_aSuspensionSpringLength[2];
                            m_fWheelsSuspensionCompression[2] = 1.0f;
                            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                                m_wheelPosition[3] = m_aSuspensionLineLength[3];
                            } else {
                                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                                }
                            }
                            m_fWheelsSuspensionCompression[3] = 1.0f;
                            return;
                        } else {
                            m_fWheelsSuspensionCompression[2] = 1.0f;
                            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                                m_wheelPosition[3] = m_aSuspensionLineLength[3];
                            } else {
                                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                                }
                            }
                            m_fWheelsSuspensionCompression[3] = 1.0f;
                            return;
                        }
                    }
                    m_wheelPosition[2] = m_aSuspensionLineLength[2];
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                } else {
                    m_fWheelsSuspensionCompression[1] = 1.0f;
                    m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
                    if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
                        if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
                            m_wheelPosition[2] = m_aSuspensionSpringLength[2];
                            m_fWheelsSuspensionCompression[2] = 1.0f;
                            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                                m_wheelPosition[3] = m_aSuspensionLineLength[3];
                            } else {
                                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                                }
                            }
                            m_fWheelsSuspensionCompression[3] = 1.0f;
                            return;
                        } else {
                            m_fWheelsSuspensionCompression[2] = 1.0f;
                            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                                m_wheelPosition[3] = m_aSuspensionLineLength[3];
                            } else {
                                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                                }
                            }
                            m_fWheelsSuspensionCompression[3] = 1.0f;
                            return;
                        }
                    }
                    m_wheelPosition[2] = m_aSuspensionLineLength[2];
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                }
            }
            m_wheelPosition[1] = m_aSuspensionLineLength[1];
            m_fWheelsSuspensionCompression[1] = 1.0f;
            m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
            if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
                if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
                    m_wheelPosition[2] = m_aSuspensionSpringLength[2];
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                } else {
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                }
            }
            m_wheelPosition[2] = m_aSuspensionLineLength[2];
            m_fWheelsSuspensionCompression[2] = 1.0f;
            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                m_wheelPosition[3] = m_aSuspensionLineLength[3];
            } else {
                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                }
            }
            m_fWheelsSuspensionCompression[3] = 1.0f;
            return;
        }
    }
    m_wheelPosition[0] = m_aSuspensionLineLength[0];
    m_fWheelsSuspensionCompression[0] = 1.0f;
    m_wheelPosition[1] = (m_wheelPosition[1] - field_998 * fWheelExtensionRate * gTimeStep);
    if (!((m_wheelPosition[1] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[1])) {
        if (m_wheelPosition[1] > m_aSuspensionSpringLength[1]) {
            m_wheelPosition[1] = m_aSuspensionSpringLength[1];
            m_fWheelsSuspensionCompression[1] = 1.0f;
            m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
            if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
                if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
                    m_wheelPosition[2] = m_aSuspensionSpringLength[2];
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                } else {
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                }
            }
            m_wheelPosition[2] = m_aSuspensionLineLength[2];
            m_fWheelsSuspensionCompression[2] = 1.0f;
            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                m_wheelPosition[3] = m_aSuspensionLineLength[3];
            } else {
                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                }
            }
            m_fWheelsSuspensionCompression[3] = 1.0f;
            return;
        } else {
            m_fWheelsSuspensionCompression[1] = 1.0f;
            m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
            if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
                if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
                    m_wheelPosition[2] = m_aSuspensionSpringLength[2];
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                } else {
                    m_fWheelsSuspensionCompression[2] = 1.0f;
                    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
                    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                        m_wheelPosition[3] = m_aSuspensionLineLength[3];
                    } else {
                        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                        }
                    }
                    m_fWheelsSuspensionCompression[3] = 1.0f;
                    return;
                }
            }
            m_wheelPosition[2] = m_aSuspensionLineLength[2];
            m_fWheelsSuspensionCompression[2] = 1.0f;
            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                m_wheelPosition[3] = m_aSuspensionLineLength[3];
            } else {
                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                }
            }
            m_fWheelsSuspensionCompression[3] = 1.0f;
            return;
        }
    }
    m_wheelPosition[1] = m_aSuspensionLineLength[1];
    m_fWheelsSuspensionCompression[1] = 1.0f;
    m_wheelPosition[2] = (m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep);
    if (!((m_wheelPosition[2] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[2])) {
        if (m_wheelPosition[2] > m_aSuspensionSpringLength[2]) {
            m_wheelPosition[2] = m_aSuspensionSpringLength[2];
            m_fWheelsSuspensionCompression[2] = 1.0f;
            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                m_wheelPosition[3] = m_aSuspensionLineLength[3];
            } else {
                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                }
            }
            m_fWheelsSuspensionCompression[3] = 1.0f;
            return;
        } else {
            m_fWheelsSuspensionCompression[2] = 1.0f;
            m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
            if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
                m_wheelPosition[3] = m_aSuspensionLineLength[3];
            } else {
                if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
                    m_wheelPosition[3] = m_aSuspensionSpringLength[3];
                }
            }
            m_fWheelsSuspensionCompression[3] = 1.0f;
            return;
        }
    }
    m_wheelPosition[2] = m_aSuspensionLineLength[2];
    m_fWheelsSuspensionCompression[2] = 1.0f;
    m_wheelPosition[3] = (m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep);
    if ((m_wheelPosition[3] - field_998 * fWheelExtensionRate * gTimeStep) < m_aSuspensionLineLength[3]) {
        m_wheelPosition[3] = m_aSuspensionLineLength[3];
    } else {
        if (m_wheelPosition[3] > m_aSuspensionSpringLength[3]) {
            m_wheelPosition[3] = m_aSuspensionSpringLength[3];
        }
    }
    m_fWheelsSuspensionCompression[3] = 1.0f;
}

// 0x6fc8a0
void CMonsterTruck::PreRender() {
    float v[3];

    if (this->m_aSuspensionSpringLength[0] < this->m_wheelPosition[0])
        this->m_wheelPosition[0] = this->m_aSuspensionSpringLength[0];
    if (this->m_aSuspensionSpringLength[1] < this->m_wheelPosition[1])
        this->m_wheelPosition[1] = this->m_aSuspensionSpringLength[1];
    if (this->m_aSuspensionSpringLength[2] < this->m_wheelPosition[2])
        this->m_wheelPosition[2] = this->m_aSuspensionSpringLength[2];
    if (this->m_aSuspensionSpringLength[3] < this->m_wheelPosition[3])
        this->m_wheelPosition[3] = this->m_aSuspensionSpringLength[3];
    CAutomobile::PreRender();
    CBaseModelInfo* mi = gModelInfos[this->m_modelIndex];
    v[0] = v[1] = v[2] = 0.0f;
    ((CVehicleModelInfo*)mi)->GetWheelPosn(0, (CVector*)v, false);
    UpdateComponentTilt(this->m_aCarNodes[19], this->m_wheelPosition[0], this->m_wheelPosition[2],
                        *(CVector*)v, true);
    ((CVehicleModelInfo*)mi)->GetWheelPosn(1, (CVector*)v, false);
    UpdateComponentTilt(this->m_aCarNodes[20], this->m_wheelPosition[1], this->m_wheelPosition[3],
                        *(CVector*)v, false);
    if (this->m_modelIndex == 0x196 && this->m_aCarNodes[22] != 0) {
        float angle = (float)this->m_wMiscComponentAngle * CMonsterTruck::DUMPER_COL_ANGLEMULT;
        SetComponentRotation(this->m_aCarNodes[22], 0, angle, true);
    }
}

// 0x6fca90
void CMonsterTruck::SetupSuspensionLines() {
    CMonsterTruck* param_1 = (CMonsterTruck*)((intptr_t)this);
    CBaseModelInfo* mi = gModelInfos[this->m_modelIndex];
    CColModel* cm = mi->m_pColModel;
    CColData* d = mi->m_pColModel->m_pColData;
    float v[3];
    float colv[3] = {0.0f, 0.0f, 0.0f}; // the disk end: (col, 0, 0)
    float col;
    float fVar1, l0, l1;
    int c, k;
    tHandlingData* x;

    field_998 = ((CVehicleModelInfo*)mi)->m_fWheelSizeFront * (float)0.5;
    if (d->m_pDisks == 0) {
        d->m_flags |= 1;
        d->m_nNoOfLines = 4;
        d->m_pDisks = (CColDisk*)RwMalloc(4 * sizeof(CColDisk), 0);
    } else if (!(d->m_flags & 1)) {
        RwFree(d->m_pDisks);
        d->m_flags |= 1;
        d->m_nNoOfLines = 4;
        d->m_pDisks = (CColDisk*)RwMalloc(4 * sizeof(CColDisk), 0);
    }

    x = param_1->m_pHandling;
    CColDisk* disks = d->m_pDisks;
    for (c = 0; c < 4; c++) {
        ((CVehicleModelInfo*)mi)->GetWheelPosn(c, (CVector*)v, false);
        col = -1.0f;
        if (c > 1) col = 1.0f;
        colv[0] = col;
        disks[c].Set(field_998, *(CVector*)v, *(CVector*)colv, field_998 * (float)0.6000000238418579, 0x3c, 0xd, 0xff);
        if (c == 1)
            disks[c].flag = 0xf;
        else if (c == 2)
            disks[c].flag = 0xe;
        else if (c == 3)
            disks[c].flag = 0x10;
        this->m_aSuspensionSpringLength[c] = v[2] + x->m_fSuspensionUpperLimit;
        this->m_aSuspensionLineLength[c] = v[2] + x->m_fSuspensionLowerLimit;
    }

    fVar1 = (1.0f - 1.0f / (x->m_fSuspensionForceLevel * (float)4.0)) * (this->m_aSuspensionSpringLength[0] - this->m_aSuspensionLineLength[0]) - this->m_aSuspensionSpringLength[0] + field_998;
    this->m_fFrontHeightAboveRoad = fVar1;
    this->m_fRearHeightAboveRoad = fVar1;
    for (k = 0; k < 4; k++) {
        float f7 = ((CVehicleModelInfo*)mi)->GetWheelSize(true);
        this->m_wheelPosition[k] = f7 * (float)0.5 - this->m_fFrontHeightAboveRoad;
        this->m_fWheelsSuspensionCompression[k] = 1.0f;
    }

    fVar1 = this->m_fFrontHeightAboveRoad - field_998;
    if (fVar1 < cm->m_vecMin.z) cm->m_vecMin.z = fVar1;
    l0 = sqrtf(cm->m_vecMin.z * cm->m_vecMin.z + cm->m_vecMin.x * cm->m_vecMin.x + cm->m_vecMin.y * cm->m_vecMin.y);
    l1 = sqrtf(cm->m_vecMax.x * cm->m_vecMax.x + cm->m_vecMax.y * cm->m_vecMax.y + cm->m_vecMax.z * cm->m_vecMax.z);
    if (l0 <= l1) l0 = l1;
    if (!(l0 <= cm->m_boundSphere.m_radius)) cm->m_boundSphere.m_radius = l0;
}

// 0x6fcd50
void CMonsterTruck::ProcessControl() {
    int i;
    for (i = 0; i < 4; i++) {
        if (m_fWheelsSuspensionCompression[i] < 1.0f) {
            m_fWheelsSuspensionCompression[i] = m_aSuspensionSpringLength[i] - m_wheelPosition[i];
            m_fWheelsSuspensionCompression[i] /= m_aSuspensionSpringLength[i] - m_aSuspensionLineLength[i];
            if (m_fWheelsSuspensionCompression[i] < 0.0f && gMonsterClampCompression)
                m_fWheelsSuspensionCompression[i] = 0.0f;
        } else {
            m_fWheelsSuspensionCompression[i] = 1.0f;
        }
    }

    CAutomobile::ProcessControl();

    if (GetWasPostponed())
        return;

    if (m_vecMoveSpeed.x != 0.0f || m_vecMoveSpeed.y != 0.0f || m_vecMoveSpeed.z != 0.0f || m_vecTurnSpeed.x != 0.0f ||
        m_vecTurnSpeed.y != 0.0f || m_vecTurnSpeed.z != 0.0f)
        ExtendSuspension();
}

// 0x6fcf60
void CMonsterTruck::ProcessControlCollisionCheck(int a1) {
    float fVar1;

    ExtendSuspension();
    CAutomobile::ProcessControlCollisionCheck(a1); // 0x6d05d0, a direct call
    fVar1 = 1.0f;
    if (1.0f <= this->m_fWheelsSuspensionCompression[0])
        this->m_fWheelsSuspensionCompression[0] = 1.0f;
    else
        this->m_fWheelsSuspensionCompression[0] = (this->m_aSuspensionSpringLength[0] - this->m_wheelPosition[0]) /
                                                  (this->m_aSuspensionSpringLength[0] - this->m_aSuspensionLineLength[0]);
    if (1.0f <= this->m_fWheelsSuspensionCompression[1])
        this->m_fWheelsSuspensionCompression[1] = 1.0f;
    else
        this->m_fWheelsSuspensionCompression[1] = (this->m_aSuspensionSpringLength[1] - this->m_wheelPosition[1]) /
                                                  (this->m_aSuspensionSpringLength[1] - this->m_aSuspensionLineLength[1]);
    if (1.0f <= this->m_fWheelsSuspensionCompression[2])
        this->m_fWheelsSuspensionCompression[2] = 1.0f;
    else
        this->m_fWheelsSuspensionCompression[2] = (this->m_aSuspensionSpringLength[2] - this->m_wheelPosition[2]) /
                                                  (this->m_aSuspensionSpringLength[2] - this->m_aSuspensionLineLength[2]);
    if (this->m_fWheelsSuspensionCompression[3] < 1.0f)
        fVar1 = (this->m_aSuspensionSpringLength[3] - this->m_wheelPosition[3]) /
                (this->m_aSuspensionSpringLength[3] - this->m_aSuspensionLineLength[3]);
    this->m_fWheelsSuspensionCompression[3] = fVar1;
}

CMonsterTruck::~CMonsterTruck() {}

// 0x6fca60 target: ??_GCMonsterTruck@@UAEPAXI@Z

// 0x6fd070
// draft: suspension and wheel contact pass (vtable slot 70). Structure follows the asm, not matched.
void CMonsterTruck::ProcessSuspension() {
    float spring[4];
    CVector rest[4]; // frame direction per wheel
    CVector speed[4]; // relative velocity at each contact point
    CVector rel[4]; // wheel points relative to this vehicle
    CVector* frame = &this->m_matrix->at;
    for (int i = 0; i < 4; i++) {
        rest[i].x = frame->x * (float)-1.0;
        rest[i].y = frame->y * (float)-1.0;
        rest[i].z = frame->z * (float)-1.0;
        if (this->m_fWheelsSuspensionCompression[i] < 1.0f) {
            CVector* centre = GetPosition();
            CVector* point = &this->m_wheelColPoint[i].point;
            rel[i].x = point->x - centre->x;
            rel[i].y = point->y - centre->y;
            rel[i].z = point->z - centre->z;
        } else {
            rel[i].x = rel[i].y = rel[i].z = 0.0f;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (this->m_fWheelsSuspensionCompression[i] < 1.0f) {
            float bias = this->m_pHandling->m_fSuspensionBiasBetweenFrontAndRear;
            if (i == 1 || i == 3)
                bias = 1.0f - bias;
            ApplySpringCollision(this->m_pHandling->m_fSuspensionForceLevel,
                                 &rest[i], &rel[i],
                                 this->m_fWheelsSuspensionCompression[i], bias,
                                 &this->m_wheelColPoint[i].normal, &spring[i]);
        }
    }

    for (int i = 0; i < 4; i++) {
        CVector tmp;
        CVector* velocity = GetSpeedAtPoint(&tmp, rel[i]);
        speed[i] = *velocity;

        CPhysical* other = (CPhysical*)this->m_apWheelCollisionEntity[i];
        if (other) {
            velocity = other->GetSpeedAtPoint(&tmp, this->m_vWheelCollisionPos[i]);
            speed[i].x -= velocity->x;
            speed[i].y -= velocity->y;
            speed[i].z -= velocity->z;
        }

        CVector* normal = &this->m_wheelColPoint[i].normal;
        if (this->m_fWheelsSuspensionCompression[i] < 1.0f && 0.35f < normal->z) {
            rest[i].x = -normal->x;
            rest[i].y = -normal->y;
            rest[i].z = -normal->z;
        }
    }

    for (int i = 0; i < 4; i++) {
        if (this->m_fWheelsSuspensionCompression[i] < 1.0f)
            ApplySpringDamping(this->m_pHandling->m_fSuspensionDampingLevel, spring[i],
                               &rest[i], &rel[i], &speed[i]);
    }

    for (int i = 0; i < 4; i++) {
        float compression = this->m_fWheelsSuspensionCompression[i];
        CEntity* entity = this->m_apWheelCollisionEntity[i];
        if (!(compression < 1.0f) || !entity || (entity->m_typeStatus & 7) != 2)
            continue;

        CVehicle* vehicle = (CVehicle*)entity;
        CColPoint* col = &this->m_wheelColPoint[i];
        if (compression < 0.5f) {
            vehicle->VehicleDamage((1.0f - compression) * gMonsterWheelDamageScale * this->m_mass,
                                   col->field_24[0], this, &col->point, &col->normal, 49);
        }

        if (col->normal.z > 0.5f) {
            CVector* vehiclePosition = vehicle->GetPosition();
            CVector point;
            point.x = col->point.x - vehiclePosition->x;
            point.y = col->point.y - vehiclePosition->y;
            point.z = col->point.z - vehiclePosition->z;
            float forceScale = gMonsterWheelPushForce * (1.0f - compression) * vehicle->m_mass;
            CVector force;
            force.x = col->normal.x * forceScale;
            force.y = col->normal.y * forceScale;
            force.z = col->normal.z * forceScale;
            vehicle->ApplyForce(force, point, true);
        }
    }
}

// 0x6fd550
// draft: per-wheel contact update with a second entity (vtable slot 22). Not matched yet.
int CMonsterTruck::ProcessEntityCollision(CEntity* other, CColPoint* colPoints) {
    if ((this->m_typeStatus & 0xf8) != 0x10) {
        this->m_vehicleFlagBytes[3] |= 1;
    }
    CColModel* colA = GetColModel();
    // The wheel positions at entry. ProcessColModels writes the line distances into the same array.
    float dist[4];
    for (int i = 0; i < 4; i++) {
        dist[i] = this->m_wheelPosition[i];
    }
    int count = 0;
    if ((m_physicalFlags & 0x9000) != 0 || (other->m_typeStatus & 7) == 3) {
        colA->m_pColData->m_nNoOfLines = 0;
    }
    if (other->m_matrix == 0) {
        other->AllocateMatrix();
        other->m_placement.UpdateMatrix(other->m_matrix);
    }
    CMatrix* mA = (CMatrix*)this->m_matrix;
    CColModel* colB = other->GetColModel();
    int numPoints = ProcessColModels(mA, colA, (CMatrix*)other->m_matrix, colB, colPoints,
                                            m_wheelColPoint, dist, false);
    if (colA->m_pColData->m_nNoOfLines == 0) {
        colA->m_pColData->m_nNoOfLines = 4;
    } else {
        for (int i = 0; i < 4; i++) {
            CColPoint& hit = m_wheelColPoint[i];
            // skip while the wheel is at or past its distance (fcompp: wheel >= dist); NaN enters the body
            if (this->m_wheelPosition[i] >= dist[i]) {
                continue;
            }
            if (!((this->m_flags & 1) != 0 || numPoints == 0)) {
                continue;
            }
            count++;
            m_fWheelsSuspensionCompression[i] = 0.0f;
            this->m_wheelPosition[i] = dist[i];
            m_anCollisionLighting[i] = hit.field_24[1];
            unsigned char otherType = other->m_typeStatus & 7;
            if (otherType == 2 || otherType == 4) {
                CEntity** ref = &m_apWheelCollisionEntity[i];
                *ref = other;
                other->RegisterReference(ref);
            }
            CVector* pt = &hit.point;
            CVector* pos = other->GetPosition();
            CVector* rel = &m_vWheelCollisionPos[i];
            rel->x = pt->x - pos->x;
            rel->y = pt->y - pos->y;
            rel->z = pt->z - pos->z;
            if (otherType == 2) {
                m_anCollisionLighting[i] = ((CVehicle*)other)->m_anCollisionLighting[i];
            }
            m_nContactSurface = hit.surfaceB;
            if (otherType == 1) {
                m_pEntityWeAreOn = other;
                this->m_flags = (this->m_flags & 0x3fffffff) | (other->m_flags & 0xc0000000);
            }
        }
    }
    if (numPoints > 0 || count > 0) {
        this->AddCollidedEntity(other);
        if ((other->m_typeStatus & 7) != 1) {
            ((CPhysical*)other)->AddCollidedEntity(this);
        }
        if (numPoints > 0) {
            unsigned char t = other->m_typeStatus & 7;
            if (t == 1 || (t == 4 && (((CPhysical*)other)->m_physicalFlags & 4) != 0)) {
                this->m_flags |= 0x1000;
            }
        }
    }
    return numPoints;
}

// 0x6fd7a0
// draft: CMonsterTruck constructor (CAutomobile base with setupSuspension = false).
// The disks of the model's collision data, the per-wheel suspension and the collision box extents.
CMonsterTruck::CMonsterTruck(int model, int createdBy) : CAutomobile(model, createdBy, false) {
    this->field_988 = 1.0f;
    this->field_98c = 1.0f;
    this->field_990 = 1.0f;
    this->field_994 = 1.0f;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    CColModel* colModel = mi->m_pColModel;
    CColData* colData = colModel->m_pColData;
    this->field_998 = (float)(mi->m_fWheelSizeFront * 0.5);
    if (colData->m_pDisks == NULL) {
        colData->m_flags |= 1;
        colData->m_nNoOfLines = 4;
        colData->m_pDisks = (CColDisk*)RwMalloc(0x90, 0);
    } else if (!(colData->m_flags & 1)) {
        RwFree(colData->m_pDisks);
        colData->m_flags |= 1;
        colData->m_nNoOfLines = 4;
        colData->m_pDisks = (CColDisk*)RwMalloc(0x90, 0);
    }
    CVector wheelPos; // [ebp-0x40]: GetWheelPosn output
    CVector end;      // [ebp-0x34]: x is set per wheel, y and z stay 0
    end.y = 0.0f;
    end.z = 0.0f;
    tHandlingData* handling = (tHandlingData*)this->m_pHandlingData;
    for (int i = 0; i < 4; i++) {
        mi->GetWheelPosn(i, &wheelPos, false);
        end.x = (i < 2) ? -1.0f : 1.0f; // 0x8a1dc8 = -1.0f
        float radius = (float)(this->field_998 * 0.6000000238418579);
        CColDisk* disk = &colData->m_pDisks[i];
        disk->Set(this->field_998, wheelPos, end, radius, 0x3c, 0xd, 0xff);
        switch (i) {
        case 1: disk->flag = 0xf; break;
        case 2: disk->flag = 0xe; break;
        case 3: disk->flag = 0x10; break;
        }
        this->m_aSuspensionSpringLength[i] = handling->m_fSuspensionUpperLimit + wheelPos.z;
        this->m_aSuspensionLineLength[i] = wheelPos.z + handling->m_fSuspensionLowerLimit;
    }
    float ratio = 1.0f - 1.0f / (float)(handling->m_fSuspensionForceLevel * 4.0); // 0x8a1de8 = 4.0
    float t = ratio * (this->m_aSuspensionSpringLength[0] - this->m_aSuspensionLineLength[0]);
    this->m_fFrontHeightAboveRoad = t - this->m_aSuspensionSpringLength[0] + this->field_998;
    this->m_fRearHeightAboveRoad = this->m_fFrontHeightAboveRoad;
    for (int k = 0; k < 4; k++) {
        this->m_wheelPosition[k] = (float)(mi->GetWheelSize(true) * 0.5 - this->m_fFrontHeightAboveRoad);
        this->m_fWheelsSuspensionCompression[k] = 1.0f;
    }
    // the collision box: min at +0, max at +0xc; the bounding sphere radius at +0x24
    float q = this->m_fFrontHeightAboveRoad - this->field_998;
    if (colModel->m_vecMin.z > q) {
        colModel->m_vecMin.z = q;
    }
    float minLen = (float)sqrt(colModel->m_vecMin.x * colModel->m_vecMin.x + colModel->m_vecMin.y * colModel->m_vecMin.y + colModel->m_vecMin.z * colModel->m_vecMin.z);
    float maxLen = (float)sqrt(colModel->m_vecMax.x * colModel->m_vecMax.x + colModel->m_vecMax.y * colModel->m_vecMax.y + colModel->m_vecMax.z * colModel->m_vecMax.z);
    float r;
    if (maxLen < minLen) {
        r = minLen;
    } else {
        r = (float)sqrt(colModel->m_vecMax.x * colModel->m_vecMax.x + colModel->m_vecMax.y * colModel->m_vecMax.y + colModel->m_vecMax.z * colModel->m_vecMax.z);
    }
    if (colModel->m_boundSphere.m_radius < r) {
        colModel->m_boundSphere.m_radius = r;
    }
    this->m_autoFlags |= 0x80;
    this->m_nVehicleSubType = 1;
}
