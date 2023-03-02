
/**
 * @brief cubic spline interpolation  with 
 *
 * @param[ref] n x 2 matrix（array） data_src (double)
 * @param[ref] ? x 2 matrix（array） data_res (double)
 * @return     (bool)
 * @retval     true
 * @retval     false
 */
bool Calc::interpolate_spline(std::vector<std::vector<double>> &data_src, std::vector<std::vector<double>> &data_res)
{
  vector<double> a;                //  array a
  vector<double> b;                //  b
  vector<double> c;                //  c
  vector<double> d;                //  a
  vector<double> h;                //  array h computation
  vector<double> v;                //  v
  std::vector<double> w;                //  w
  std::vector<std::vector<double>> calc_mtx; // calc matrix mtx
  std::size_t i;                        // loop
  double s;                             // step
  double x;                             //  x
  double y;                             //  y
  unsigned int idx;                     // idx
  unsigned int n = data_res.size();

  try
  {
    if (!calc_h(data_src, h))
    {
      std::cout << "[ERROR] H array could not be calculated!" << std::endl;
      return false;
    };
    if (!calc_w(data_src, h, w))
    {
      std::cout << "[ERROR] W array could not be calculated!" << std::endl;
      return false;
    };
    if (!gen_mtx(h, w, calc_mtx))
    {
      std::cout << "[ERROR] Matrix could not be generated!" << std::endl;
      return false;
    };
    if (!calc_v(calc_mtx, v))
    {
      std::cout << "[ERROR] V array could not be calculated!" << std::endl;
      return false;
    };
    if (!calc_b(v, b))
    {
      std::cout << "[ERROR] B array could not be calculated!" << std::endl;
      return false;
    };
    if (!calc_a(v, a))
    {
      std::cout << "[ERROR] B array could not be calculated!" << std::endl;
      return false;
    };
    if (!calc_d(v, d))
    {
      std::cout << "[ERROR] D array could not be calculated!" << std::endl;
      return false;
    };
    if (!calc_c(v, c))
    {
      std::cout << "[ERROR] C array could not be calculated!" << std::endl;
      return false;
    };

    s = 0.1;
    for (i = 0; i <= (data_src[n - 1][0] - data_src[0][0]) / s; i++)
    {
      std::vector<double> row;
      x = i * s;
      idx = search_i(x);
      y = a[idx] * std::pow(x - data_src[idx][0], 3.0) + b[idx] * std::pow(x - data_src[idx][0], 2.0) +
          c[idx] * (x - data_src[idx][0]) + d[idx];
      row.push_back(x);
      row.push_back(y);
      data_res.push_back(row);
    }
  }
  catch (...)
  {
    return false;
  }

  return true;
}


bool Calc::calc_a(std::vector<double> &v, std::vector<double> &a)
{
  std::size_t i;

  try
  {
    for (i = 0; i < n - 1; i++)
      a.push_back((v[i + 1] - v[i]) / (6 * (data_src[i + 1][0] - data_src[i][0])));
  }
  catch (...)
  {
    return false;
  }

  return true;
}

bool Calc::calc_b(std::vector<double> &v, std::vector<double> &b)
{
  std::size_t i;

  try
  {
    for (i = 0; i < n - 1; i++)
      b.push_back(v[i] / 2.0);
  }
  catch (...)
  {
    return false;
  }

  return true;
}

bool Calc::calc_c(std::vector<double> &v, std::vector<double> &c)
{
  std::size_t i;

  try
  {
    for (i = 0; i < n - 1; i++)
      c.push_back((data_src[i + 1][1] - data_src[i][1]) / (data_src[i + 1][0] - data_src[i][0]) -
                  (data_src[i + 1][0] - data_src[i][0]) * (2.0 * v[i] + v[i + 1]) / 6.0);
  }
  catch (...)
  {
    return false;
  }

  return true;
}

bool Calc::calc_d(std::vector<double> &v, std::vector<double> &d)
{
  std::size_t i;

  try
  {
    for (i = 0; i < n; i++)
      d.push_back(data_src[i][1]);
  }
  catch (...)
  {
    return false;
  }

  return true;
}

bool Calc::calc_h(std::vector<std::vector<double>> &data, std::vector<double> &h)
{
  std::size_t i;

  try
  {
    for (i = 0; i < n - 1; i++)
      h.push_back(data[i + 1][0] - data[i][0]);
  }
  catch (...)
  {
    return false;
  }

  return true;
}

bool Calc::calc_v(std::vector<std::vector<double>> &mtx, std::vector<double> &v)
{
  std::size_t i;
  std::vector<double> g; // Gauss-Jordan

  try
  {
    if (!solve_gauss_jordan(mtx, g))
    {
      std::cout << "[ERROR] Could not be solved by Gauss-Jordan!" << std::endl;
      return false;
    };
    v.push_back(0.0);
    for (i = 0; i < n - 2; i++)
      v.push_back(g[i]);
    v.push_back(0.0);
  }
  catch (...)
  {
    return false;
  }

  return true;
}

bool Calc::calc_w(std::vector<std::vector<double>> &data, std::vector<double> &h, std::vector<double> &w)
{
  std::size_t i;

  try
  {
    for (i = 1; i < n - 1; i++)
      w.push_back(6.0 * ((data[i + 1][1] - data[i][1]) / h[i] - (data[i][1] - data[i - 1][1]) / h[i - 1]));
  }
  catch (...)
  {
    return false;
  }

  return true;
}

bool Calc::gen_mtx(std::vector<double> &h, std::vector<double> &w, std::vector<std::vector<double>> &mtx)
{
  std::size_t i;
  std::size_t j;

  try
  {
    for (i = 0; i < n - 2; i++)
    {
      std::vector<double> row;
      for (j = 0; j < n - 1; j++)
        row.push_back(0.0);
      mtx.push_back(row);
    }
    for (i = 0; i < n - 2; i++)
    {
      mtx[i][i] = 2.0 * (h[i] + h[i + 1]);
      mtx[i][n - 2] = w[i];
      if (i == 0)
        continue;
      mtx[i - 1][i] = h[i];
      mtx[i][i - 1] = h[i];
    }
  }
  catch (...)
  {
    return false;
  }

  return true;
}

bool Calc::solve_gauss_jordan(std::vector<std::vector<double>> &mtx, std::vector<double> &g)
{
  std::size_t i;
  std::size_t j;
  std::size_t k;
  double p;
  double d;

  try
  {
    for (k = 0; k < n - 2; k++)
    {
      p = mtx[k][k];
      for (j = k; j < n - 1; j++)
        mtx[k][j] /= p;
      for (i = 0; i < n - 2; i++)
      {
        if (i == k)
          continue;
        d = mtx[i][k];
        for (j = k; j < n - 1; j++)
          mtx[i][j] -= d * mtx[k][j];
      }
    }
    for (i = 0; i < n - 2; i++)
      g.push_back(mtx[i][n - 2]);
  }
  catch (...)
  {
    return false;
  }

  return true;
}

unsigned int Calc::search_i(double x)
{
  std::size_t i;
  std::size_t j;
  double k;

  try
  {
    i = 0.0;
    j = n - 1;
    while (i < j)
    {
      k = (i + j) / 2.0;
      if (data_src[k][0] < x)
      {
        i = k + 1;
      }
      else
      {
        j = k;
      }
    }
    if (i > 0.0)
      i--;
    return i;
  }
  catch (...)
  {
    return 0;
  }
