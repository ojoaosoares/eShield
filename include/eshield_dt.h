/* Auto-generated from ml/dt_rules.json (BCCC QUIC 2025 DecisionTree). */
#ifndef ESHIELD_DT_H
#define ESHIELD_DT_H

#define ESHIELD_DT_NFEAT 21

static inline int eshield_dt_predict(const float f[ESHIELD_DT_NFEAT])
{
    if (f[19] <= 95.5000f) {
        if (f[1] <= 20.5000f) {
            if (f[0] <= 20.5000f) {
                if (f[0] <= 2.5000f) {
                    if (f[17] <= 52.0000f) {
                        if (f[19] <= 17.5000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[5] <= 1129.0000f) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[1] <= 8.5000f) {
                        if (f[1] <= 2.5000f) {
                            return 0;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[5] <= 1130.5000f) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                if (f[5] <= 1130.5000f) {
                    if (f[1] <= 0.5000f) {
                        if (f[0] <= 72.5000f) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[8] <= 0.5000f) {
                        return 0;
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            if (f[17] <= 1088.0000f) {
                if (f[18] <= 73.5000f) {
                    if (f[18] <= 72.5000f) {
                        if (f[0] <= 18.5000f) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[1] <= 45.0000f) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[17] <= 319.5000f) {
                        if (f[18] <= 318.5000f) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[17] <= 320.5000f) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                return 0;
            }
        }
    } else {
        if (f[5] <= 1024.5000f) {
            if (f[17] <= 272.5000f) {
                if (f[1] <= 1.5000f) {
                    if (f[19] <= 240.5000f) {
                        if (f[5] <= 164.5000f) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[16] <= 251.5000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[16] <= 248.5000f) {
                        if (f[0] <= 101.5000f) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[17] <= 249.5000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                if (f[17] <= 350.5000f) {
                    if (f[0] <= 201.5000f) {
                        if (f[19] <= 349.5000f) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[10] <= 0.5000f) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[1] <= 1.5000f) {
                        if (f[16] <= 395.5000f) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 38.5000f) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        } else {
            if (f[19] <= 96.5000f) {
                return 0;
            } else {
                return 0;
            }
        }
    }
}

#endif /* ESHIELD_DT_H */
