# Contributing to Amdahl-Gustafson Validation Project

Thank you for your interest in contributing to this project! This document provides guidelines for contributing.

## How to Contribute

### Reporting Bugs

If you find a bug, please open an issue with:
- A clear, descriptive title
- Steps to reproduce the issue
- Expected vs. actual behavior
- Your environment (OS, GCC version, CPU cores)
- Relevant code snippets or error messages

### Suggesting Enhancements

We welcome suggestions for:
- New workload implementations
- Additional scalability models to test
- Performance optimizations
- Documentation improvements

Please open an issue describing your enhancement with use cases and potential implementation details.

### Pull Requests

1. **Fork the repository** and create a new branch:
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **Make your changes:**
   - Follow the existing code style
   - Add comments for complex logic
   - Update documentation as needed

3. **Test your changes:**
   ```bash
   make clean && make
   python3 scripts/run_experiments_with_empirical_p.py
   ```

4. **Commit with clear messages:**
   ```bash
   git commit -m "Add: description of what you added"
   ```

5. **Push and create a Pull Request:**
   ```bash
   git push origin feature/your-feature-name
   ```

## Code Style Guidelines

### C Code
- Use 4-space indentation
- Place opening braces on the same line
- Use descriptive variable names
- Add comments for non-obvious logic
- Follow OpenMP best practices

### Python Code
- Follow PEP 8 style guide
- Use meaningful function and variable names
- Add docstrings to functions
- Use type hints where appropriate

## Adding New Workloads

To add a new workload implementation:

1. Create a new `.c` file in `src/`
2. Implement both sequential and parallel versions
3. Add timing code using `omp_get_wtime()`
4. Update `Makefile` to include the new target
5. Add description to `README.md`
6. Run experiments and document results

## Questions?

Feel free to open an issue for any questions about contributing!
