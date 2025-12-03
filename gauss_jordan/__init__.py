"""
gauss_jordan - Python package for Gauss-Jordan elimination

Provides C++ implementations of:
- solve(A, b) / solve_numpy(A, b): Solve linear system Ax = b
- inverse(A) / inverse_numpy(A): Compute matrix inverse A^(-1)

Example:
    >>> import numpy as np
    >>> from gauss_jordan import GaussJordan
    >>> 
    >>> A = np.array([[2.0, 1.0], [1.0, 3.0]])
    >>> b = np.array([4.0, 5.0])
    >>> x = GaussJordan.solve_numpy(A, b)
    >>> print(x)  # [1.4, 1.2]
"""

from .gauss_jordan_core import GaussJordan

__all__ = ['GaussJordan']
__version__ = '0.1.0'

