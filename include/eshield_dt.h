/* Auto-generated integer DecisionTree for XDP (features scaled by 1000). */
#ifndef ESHIELD_DT_H
#define ESHIELD_DT_H

#define ESHIELD_DT_NFEAT 21

static __always_inline int eshield_dt_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[19] <= 95500LL) {
        if (f[1] <= 20500LL) {
            if (f[0] <= 20500LL) {
                if (f[0] <= 2500LL) {
                    if (f[17] <= 52000LL) {
                        if (f[19] <= 17500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[5] <= 1129000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[1] <= 8500LL) {
                        if (f[1] <= 2500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[5] <= 1130500LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                if (f[5] <= 1130500LL) {
                    if (f[1] <= 500LL) {
                        if (f[0] <= 72500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[8] <= 500LL) {
                        return 0;
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            if (f[17] <= 1088000LL) {
                if (f[18] <= 73500LL) {
                    if (f[18] <= 72500LL) {
                        if (f[0] <= 18500LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[1] <= 45000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[17] <= 319500LL) {
                        if (f[18] <= 318500LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[17] <= 320500LL) {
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
        if (f[5] <= 1024500LL) {
            if (f[17] <= 272500LL) {
                if (f[1] <= 1500LL) {
                    if (f[19] <= 240500LL) {
                        if (f[5] <= 164500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[16] <= 251500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[16] <= 248500LL) {
                        if (f[0] <= 101500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[17] <= 249500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                if (f[17] <= 350500LL) {
                    if (f[0] <= 201500LL) {
                        if (f[19] <= 349500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[10] <= 500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[1] <= 1500LL) {
                        if (f[16] <= 395500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 38500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        } else {
            if (f[19] <= 96500LL) {
                return 0;
            } else {
                return 0;
            }
        }
    }
}

#endif /* ESHIELD_DT_H */
