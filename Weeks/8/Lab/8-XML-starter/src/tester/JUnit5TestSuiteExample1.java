package tester;


import org.junit.platform.runner.JUnitPlatform;
import org.junit.platform.suite.api.IncludeClassNamePatterns;
import org.junit.platform.suite.api.SelectPackages;
import org.junit.runner.RunWith;
import org.junit.runners.JUnit4;

//@RunWith(JUnitPlatform.class)
@RunWith(JUnitPlatform.class)
@SelectPackages("tester")
@IncludeClassNamePatterns({"*"})
//@IncludeClassNamePatterns({"^.*Tests?$"})
public class JUnit5TestSuiteExample1
{
}

/*
import org.junit.platform.runner.JUnitPlatform;
import org.junit.platform.suite.api.IncludeClassNamePatterns;
import org.junit.platform.suite.api.SelectPackages;
import org.junit.runner.RunWith;
import org.junit.runners.JUnit4;

//@RunWith(JUnitPlatform.class)
@RunWith(JUnitPlatform.class)
@SelectPackages("tester")
@IncludeClassNamePatterns({"*"})
//@IncludeClassNamePatterns({"^.*Tests?$"})
public class JUnit5TestSuiteExample1
{
}
 */