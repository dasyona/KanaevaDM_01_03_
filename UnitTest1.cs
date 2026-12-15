using KanaevaDV_01_03;
using Microsoft.VisualStudio.TestTools.UnitTesting;

namespace Tests
{
    [TestClass]
    public class OperatorTests
    {
        [TestMethod]
        public void Test_Base_Q()
        {
            var op = new MobileOperator("Test", 2.0, 10.0);
            // cost =2,area =10. Q = (100 * 10)/2 =500
            Assert.AreEqual(500.0, op.CalculateQ());
        }

        [TestMethod]
        public void Test_Child_Qp_With_Fee()
        {
            // P = true Qp = 0.5 * Q.
            var op = new MobileOperatorChild("Test", 2.0, 10.0, true);
            Assert.AreEqual(250.0, op.CalculateQ());
        }

        [TestMethod]
        public void Test_Child_Qp_Without_Fee()
        {
            // P = falseQp = 2.5 * Q.
            var op = new MobileOperatorChild("Test", 2.0, 10.0, false);
            Assert.AreEqual(1250.0, op.CalculateQ());
        }

        [TestMethod]
        public void Test_Base_Q_Zero_Area()
        {
            // Площадь
            var op = new MobileOperator("Тест", 2.0, 0.0);
            Assert.AreEqual(0.0, op.CalculateQ());
        }

        [TestMethod]
        public void Test_Child_Qp_Big_Coverage()
        {
            var op = new MobileOperatorChild("Крупный", 1.0, 1000.0, false);
            Assert.AreEqual(250000.0, op.CalculateQ());
        }
    }
}

